/*
 * Fidelity test for play_demo_record (fn_0B5A0).
 * Far routine, no arguments. fn_031FF (stack check) and the callees
 * fn_0761E, fn_0772B and fn_07A6D are recording stubs. read_file
 * (fn_19767) is a recording stub that writes 11 random record bytes into
 * the caller's buffer (ss:[bp-0xE] of the caller, whose BP is intact) and
 * returns 1 on three calls in four, else 0 or random (short read).
 * Word ds:[0x96] (demo playback active) is 0 on a quarter of the cases,
 * else nonzero; word ds:[0x94] (wait count) is 0, 1, small or random. The
 * record type byte is 1, 2, 3, another value or random. Every stub
 * returns. The lifted copy's unreachable tail (a copy of fn_0B666) names
 * fn_086FD, fn_089F8 and fn_087F5, which are stubs too; it never runs.
 * ds:[0x3DE4] is 0 on a quarter of the cases else 0xFFFF. DS is 0x2000,
 * the stack at 8000:F000. Full CPU (including flags), full memory image
 * and event logs compared against the verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "runtime16.h"
#include "test/callee_stub.h"

void play_demo_record(CPU *cpu);

FID_FAR_STUB(fn_0761E, 0x0761E)
FID_FAR_STUB(fn_0772B, 0x0772B)
FID_FAR_STUB(fn_07A6D, 0x07A6D)
FID_FAR_STUB(fn_086FD, 0x086FD)
FID_FAR_STUB(fn_089F8, 0x089F8)
FID_FAR_STUB(fn_087F5, 0x087F5)

static int rec_type_mode;
/* read_file: args [bp+6] buf off, [bp+8] buf seg, ...; caller's bp intact */
void fn_19767(CPU *cpu)
{
    uint16_t off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    static const uint8_t types[] = { 1, 2, 3, 0, 4, 0xFF };
    fid_stub(cpu, 0x19767, 1);
    for (int k = 0; k < 11; k++)
        mem_write8(cpu, seg, (uint16_t)(off + k), (uint8_t)fid_input());
    mem_write8(cpu, seg, off, rec_type_mode == 6 ? (uint8_t)fid_input() : types[rec_type_mode]);
    cpu->ax = (fid_input() % 4) != 0 ? 1 : (uint16_t)(fid_input() % 2);
}

static void fn_0B5A0_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B5A0");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xE)); /* sub sp, 0xE */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0B5A0_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0B5A0_000011:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x96), 0x0); /* cmp word ds:[0x96], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0B5A0_00001B;  /* jne 0x001B */
    goto L_fn_0B5A0_0000C2;                  /* jmp 0x00C2 */
L_fn_0B5A0_00001B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x94), 0x0); /* cmp word ds:[0x94], 0x0 */
    if (cc_e(cpu)) goto L_fn_0B5A0_00002A;   /* je 0x002A */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x94, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x94), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x94] */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0B5A0_00002A:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3C6D)); /* push word ds:[0x3C6D] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x3C6B)); /* push word ds:[0x3C6B] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xB);               /* mov ax, 0xB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0xE)); /* lea ax, word ss:[bp+-0xE] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)), 0x1); /* cmp word ss:[bp+-0x2], 0x1 */
    if (cc_e(cpu)) goto L_fn_0B5A0_000054;   /* je 0x0054 */
    mem_write8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE), (uint8_t)(0x3)); /* mov byte ss:[bp+-0xE], 0x3 */
L_fn_0B5A0_000054:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xE))); /* mov al, byte ss:[bp+-0xE] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, 0x1);          /* cmp ax, 0x1 */
    if (cc_e(cpu)) goto L_fn_0B5A0_00006C;   /* je 0x006C */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_0B5A0_0000AE;   /* je 0x00AE */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_0B5A0_0000BD;   /* je 0x00BD */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0B5A0_00006C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xD))); /* mov ax, word ss:[bp+-0xD] */
    mem_write16(cpu, cpu->ds, 0x7BBA, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBA], ax */
    mem_write16(cpu, cpu->ds, 0x9AB5, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB5], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xB))); /* mov ax, word ss:[bp+-0xB] */
    mem_write16(cpu, cpu->ds, 0x7BBC, (uint16_t)(cpu->ax)); /* mov word ds:[0x7BBC], ax */
    mem_write16(cpu, cpu->ds, 0x9AB7, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB7], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x9))); /* mov al, byte ss:[bp+-0x9] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0x9AAF, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AAF], ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8))); /* mov al, byte ss:[bp+-0x8] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0x9ABB, (uint16_t)(cpu->ax)); /* mov word ds:[0x9ABB], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x7))); /* mov ax, word ss:[bp+-0x7] */
    mem_write16(cpu, cpu->ds, 0x9ABD, (uint16_t)(cpu->ax)); /* mov word ds:[0x9ABD], ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x5))); /* mov ax, word ss:[bp+-0x5] */
    mem_write16(cpu, cpu->ds, 0x9AB3, (uint16_t)(cpu->ax)); /* mov word ds:[0x9AB3], ax */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBC)); /* push word ds:[0x7BBC] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x7BBA)); /* push word ds:[0x7BBA] */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0761E(cpu);                           /* call 0693:0CEE */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0B5A0_0000AE:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xD))); /* mov ax, word ss:[bp+-0xD] */
    mem_write16(cpu, cpu->ds, 0x94, (uint16_t)(cpu->ax)); /* mov word ds:[0x94], ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_07A6D(cpu);                           /* call 0693:113D */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0B5A0_0000BD:;
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0772B(cpu);                           /* call 0693:0DFB */
L_fn_0B5A0_0000C2:;
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0B5A0_0000D1;   /* ja 0x00D1 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0B5A0_0000D1:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov bx, word ds:[0x3C5A] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C8B))); /* mov al, byte ds:[bx+0x3C8B] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3C89)); /* cmp ax, word ds:[0x3C89] */
    if (cc_e(cpu)) goto L_fn_0B5A0_00010A;   /* je 0x010A */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C8B))); /* mov al, byte ds:[bx+0x3C8B] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
    { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C73))); /* push word ds:[bx+0x3C73] */
    push16(cpu, mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C71))); /* push word ds:[bx+0x3C71] */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_086FD(cpu);                           /* call 0862:00DD */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3C5A)); /* mov bx, word ds:[0x3C5A] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x3C8B))); /* mov al, byte ds:[bx+0x3C8B] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ds, 0x3C89, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C89], ax */
L_fn_0B5A0_00010A:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_089F8(cpu);                           /* call 0862:03D8 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x3DFF)); /* mov al, byte ds:[0x3DFF] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->dx = (uint16_t)(0x9);               /* mov dx, 0x9 */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_087F5(cpu);                           /* call 0862:01D5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0B5A0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x96, (i % 4) == 0 ? 0 : (uint16_t)(1 + fid_rand() % 3));
        switch (i % 5) {
        case 0: fid_poke16(c.ds, 0x94, 0); break;
        case 1: fid_poke16(c.ds, 0x94, 1); break;
        case 2: fid_poke16(c.ds, 0x94, (uint16_t)(fid_rand() % 5)); break;
        default: fid_poke16(c.ds, 0x94, fid_rand16()); break;
        }
        rec_type_mode = (i / 5) % 7;
        fid_poke16(c.ds, 0x3C6B, fid_rand16());
        fid_poke16(c.ds, 0x3C6D, fid_rand16());
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_0B5A0_lifted, play_demo_record, &c);
    }
    fid_done("fn_0B5A0");
    return 0;
}

/*
 * Fidelity test for detect_tandy_bios (fn_1B51C).
 * No arguments. The ROM area F000:C000..FFFF is filled with random bytes
 * without 'T'; then on some cases a "Tandy" (mixed case) is planted at a
 * random place, on others "T" followed by bytes that do not spell
 * "andy", and on others both. ds:0x5844 holds "andy". The stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event
 * logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

void detect_tandy_bios(CPU *cpu);

static void fn_1B51C_lifted(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1B51C");
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(0xF000);            /* mov ax, 0xF000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(0xC000);            /* mov di, 0xC000 */
    cpu->cx = (uint16_t)(0x3FF0);            /* mov cx, 0x3FF0 */
    cpu->flags &= ~FLAG_DF;                  /* cld */
L_fn_1B51C_00000D:;
    cpu->al = (uint8_t)(0x54);               /* mov al, 0x54 */
    while (cpu->cx != 0) { cpu->cx--;        /* repnz scasb */
        flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->es, cpu->di)); cpu->di += df(cpu) ? -1 : 1; /* scasb */
        if (zf(cpu)) break;
    }
    if (cc_e(cpu)) goto L_fn_1B51C_000017;   /* je 0x0017 */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
    goto L_fn_1B51C_00003D;                  /* jmp 0x003D */
L_fn_1B51C_000017:;
    cpu->si = (uint16_t)(0x5844);            /* mov si, 0x5844 */
    push16(cpu, cpu->cx);                    /* push cx */
    cpu->cx = (uint16_t)(0x4);               /* mov cx, 0x4 */
    { uint8_t _r = cpu->ah ^ cpu->ah; flags_logic8(cpu, _r); cpu->ah = (uint8_t)(_r); } /* xor ah, ah */
L_fn_1B51C_000020:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, cpu->di)); /* mov al, byte es:[di] */
    { uint8_t _r = cpu->al | 0x20; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* or al, 0x20 */
    flags_cmp8(cpu, cpu->al, mem_read8(cpu, cpu->ds, cpu->si)); /* cmp al, byte ds:[si] */
    if (cc_e(cpu)) goto L_fn_1B51C_00002B;   /* je 0x002B */
    { int _cf = cf(cpu); cpu->ah = (uint8_t)(flags_add8(cpu, cpu->ah, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ah */
L_fn_1B51C_00002B:;
    { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_add16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc di */
    { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_1B51C_000020; /* loop 0x0020 */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    flags_cmp8(cpu, cpu->ah, 0x0);           /* cmp ah, 0x0 */
    if (cc_ne(cpu)) goto L_fn_1B51C_000039;  /* jne 0x0039 */
    cpu->al = (uint8_t)(0xFF);               /* mov al, 0xFF */
    goto L_fn_1B51C_00003D;                  /* jmp 0x003D */
L_fn_1B51C_000039:;
    RECOMP_TICK(cpu);
    cpu->cx--; if (cpu->cx != 0) goto L_fn_1B51C_00000D; /* loop 0x000D */
    { uint8_t _r = cpu->al ^ cpu->al; flags_logic8(cpu, _r); cpu->al = (uint8_t)(_r); } /* xor al, al */
L_fn_1B51C_00003D:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    static const char andy[] = "andy";
    static const char mixed[] = "ANDYandyAnDy";
    fid_init(0x1B51C0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        for (int k = 0; k < 4; k++)
            fid_poke8(c.ds, (uint16_t)(0x5844 + k), (uint8_t)andy[k]);
        for (uint32_t o = 0xC000; o <= 0xFFFF; o++) {
            uint8_t b = (uint8_t)fid_rand();
            if (b == 'T') b = 'X';
            fid_poke8(0xF000, (uint16_t)o, b);
        }
        int mode = i % 4;
        if (mode == 1 || mode == 3) {
            /* decoys: 'T' not followed by "andy" */
            int nd = 1 + (int)(fid_rand() % 4);
            for (int d = 0; d < nd; d++) {
                uint16_t p = (uint16_t)(0xC000 + fid_rand() % 0x3F00);
                fid_poke8(0xF000, p, 'T');
                for (int k = 1; k <= 4; k++) {
                    uint8_t b = (uint8_t)('a' + fid_rand() % 26);
                    fid_poke8(0xF000, (uint16_t)(p + k), b);
                }
                fid_poke8(0xF000, (uint16_t)(p + 1 + fid_rand() % 4), 'q');
            }
        }
        if (mode == 2 || mode == 3) {
            uint16_t p = (uint16_t)(0xC000 + fid_rand() % 0x3F00);
            fid_poke8(0xF000, p, 'T');
            int v = (int)(fid_rand() % 3);
            for (int k = 0; k < 4; k++)
                fid_poke8(0xF000, (uint16_t)(p + 1 + k), (uint8_t)mixed[v * 4 + k]);
        }
        if ((i % 16) == 5) {
            /* 'T' as the last scanned byte, with no room for "andy" */
            fid_poke8(0xF000, 0xFFEF, 'T');
        }
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, NULL, 0, 0x1111, ret_ip);
        fid_run(fn_1B51C_lifted, detect_tandy_bios, &c);
    }
    fid_done("fn_1B51C");
    return 0;
}

/*
 * Fidelity test for fn_113FA (type0_control_handler).
 * Stubs fn_0FA1E and fn_1101A. Message cycles through 0x32, 0x35, 0, 1, 2, 3, 0x33 and 0x34, random in 1 of 8 cases. The text far pointer (record +0x12/+0x14 or the param pair) is 0:0 in 1 of 4 cases.
 * Full CPU, memory, and event log compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void type0_control_handler(CPU *cpu);
#define CLEANED type0_control_handler

FID_FAR_STUB(fn_0FA1E, 0x0FA1E)
FID_FAR_STUB(fn_1101A, 0x1101A)

static void fn_113FA_lifted(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("fn_113FA");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_113FA_000015;   /* ja 0x0015 */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_113FA_000015:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    flags_cmp16(cpu, cpu->ax, 0x32);         /* cmp ax, 0x32 */
    if (cc_e(cpu)) goto L_fn_113FA_000044;   /* je 0x0044 */
    flags_cmp16(cpu, cpu->ax, 0x35);         /* cmp ax, 0x35 */
    if (cc_e(cpu)) goto L_fn_113FA_000023;   /* je 0x0023 */
    goto L_fn_113FA_000090;                  /* jmp 0x0090 */
L_fn_113FA_000023:;
    cpu->al = (uint8_t)(0xF5);               /* mov al, 0xF5 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x8))); /* push word es:[bx+0x8] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_10AE); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0FA1E(cpu);                           /* call 0F0B:096E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
L_fn_113FA_000044:;
    flags_cmp16(cpu, cpu->si, 0x32);         /* cmp si, 0x32 */
    if (cc_ne(cpu)) goto L_fn_113FA_00005C;  /* jne 0x005C */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x14))); /* mov ax, word es:[bx+0x14] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x12))); /* mov dx, word es:[bx+0x12] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
    goto L_fn_113FA_000068;                  /* jmp 0x0068 */
L_fn_113FA_00005C:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov ax, word ss:[bp+0xE] */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* mov dx, word ss:[bp+0xC] */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
L_fn_113FA_000068:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2)); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ss:[bp+-0x2] */
    if (cc_e(cpu)) goto L_fn_113FA_000090;   /* je 0x0090 */
    cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6))); /* push word es:[bx+0x6] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x4))); /* push word es:[bx+0x4] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_10AE);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1101A(cpu);                           /* call 0xFC20 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    goto L_fn_113FA_000090;                  /* jmp 0x0090 */
L_fn_113FA_000090:;
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    static const uint16_t msgs[] = { 0x32, 0x35, 0, 1, 2, 3, 0x33, 0x34 };
    const int nmsg = (int)(sizeof msgs / sizeof msgs[0]);
    fid_init(0x113FA001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        /* Control record far pointer: keep it inside the image. */
        uint16_t rec_off = (uint16_t)(0x1000 + fid_rand() % 0x2000);
        uint16_t rec_seg = (uint16_t)(0x3000 + fid_rand() % 0x1000);
        uint16_t msg = (i % 8) == 7 ? fid_rand16() : msgs[(i / 8) % nmsg + 0];
        if ((i % 8) != 7)
            msg = msgs[i % nmsg];
        /* Text far pointers: record[+0x12..+0x14] and the param pair, 0:0 in 1 of 4. */
        uint16_t t_off = (i % 4) == 0 ? 0 : fid_rand16();
        uint16_t t_seg = (i % 4) == 1 ? 0 : fid_rand16();
        fid_poke16(rec_seg, (uint16_t)(rec_off + 0x12), t_off);
        fid_poke16(rec_seg, (uint16_t)(rec_off + 0x14), t_seg);
        uint16_t p_lo = (i % 4) == 2 ? 0 : fid_rand16();
        uint16_t p_hi = (i % 4) == 3 ? 0 : fid_rand16();
        uint16_t args[5] = { rec_off, rec_seg, msg, p_lo, p_hi };
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 5, 0x10AE, ret_ip);
        fid_run(fn_113FA_lifted, CLEANED, &c);
    }
    printf("fn_113FA: 4000 cases ok\n");
    return 0;
}

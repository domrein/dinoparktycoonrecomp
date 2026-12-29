/*
 * Fidelity test for fn_0B6CD (redraw_view_page).
 * DS = 0x2000. fn_19D34, fn_1A39A, fn_19962 and the stack check fn_031FF
 * are recording stubs; the indirect call through ds:[0x97E3] is recorded by
 * the harness dispatch_far. The selector argument is 0, 3, or another value
 * (1, 2, 4, 0xFFFF or random), so the local page is written both ways and
 * left as the stack held it. Byte ds:[0x4292] is 0, 1 or random. The
 * fn_19D34 stub returns AX 0 half the time so both follow-up calls run, and
 * sometimes rewrites the argument on the stack, which the function re-reads
 * afterwards. Stack limit low or high; return IP 0xFFFF, 0 and a real IP.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void fn_19D34(CPU *cpu)
{
    uint16_t argp = (uint16_t)(cpu->sp + 4);
    fid_stub(cpu, 0x19D34, 1);
    if (cpu->bx & 1)
        cpu->ax = 0;
    else
        cpu->ax |= 1;
    if (cpu->cx & 1)
        mem_write8(cpu, cpu->ss, argp, (uint8_t)cpu->dx);
}

FID_FAR_STUB(fn_1A39A, 0x1A39A)
FID_FAR_STUB(fn_19962, 0x19962)

void redraw_view_page(CPU *cpu);

static void fn_0B6CD_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0B6CD");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x2)); /* sub sp, 0x2 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0B6CD_000011;   /* ja 0x0011 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0B6CD_000011:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0B6CD_00001F;   /* je 0x001F */
    flags_cmp16(cpu, cpu->ax, 0x3);          /* cmp ax, 0x3 */
    if (cc_e(cpu)) goto L_fn_0B6CD_000029;   /* je 0x0029 */
    goto L_fn_0B6CD_000036;                  /* jmp 0x0036 */
L_fn_0B6CD_00001F:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
    goto L_fn_0B6CD_000036;                  /* jmp 0x0036 */
L_fn_0B6CD_000029:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
    cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
L_fn_0B6CD_000036:;
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov al, byte ss:[bp+-0x2] */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0x97E3; uint16_t _s=cpu->ds; push16(cpu,SEG_0B29); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x97E3] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19D34(cpu);                           /* call 1984:04F4 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_0B6CD_00005A;   /* je 0x005A */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1A39A(cpu);                           /* call 1984:0B5A */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
L_fn_0B6CD_00005A:;
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov al, byte ss:[bp+0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19962(cpu);                           /* call 1984:0122 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x0B6CD0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[1];
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;

        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        switch (i % 6) {
        case 0: args[0] = 0; break;
        case 1: args[0] = 3; break;
        case 2: args[0] = 1; break;
        case 3: args[0] = 0xFFFF; break;
        case 4: args[0] = 0x0300; break;
        default: args[0] = fid_rand16(); break;
        }
        fid_poke8(c.ds, 0x4292, (i & 1) ? (uint8_t)(fid_rand() % 2) : (uint8_t)fid_rand());
        fid_poke16(c.ds, 0x97E3, fid_rand16());
        fid_poke16(c.ds, 0x97E5, fid_rand16());
        fid_far_frame(&c, args, 1, 0x1111, (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF));
        fid_run(fn_0B6CD_lifted, redraw_view_page, &c);
    }
    fid_done("fn_0B6CD");
    return 0;
}

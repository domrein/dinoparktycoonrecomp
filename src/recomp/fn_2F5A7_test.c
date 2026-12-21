/*
 * Fidelity test for unlock_handle (fn_2F5A7).
 * Argument: far pointer to a handle. No stack check. The handle table is
 * segment 0x3000, end 60; the handle is 3000:entry (sometimes another
 * segment, sometimes offset >= end). Handle flags have bit 0x08 set a
 * third of the time. The handle segment word +2 points at 4001 so the
 * block header is at 4000. The error handler ds:[0x7434] is set or null;
 * the indirect far call is recorded by dispatch_far.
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

void unlock_handle(CPU *cpu);


static void fn_2F5A7_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F5A7");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->cx = (uint16_t)(cpu->es);           /* mov cx, es */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->di = _o; cpu->es = _s; } /* les di, word ss:[bp+0x6] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7424)); /* mov ax, word ds:[0x7424] */
    cpu->bx = (uint16_t)(cpu->es);           /* mov bx, es */
    flags_cmp16(cpu, cpu->ax, cpu->bx);      /* cmp ax, bx */
    if (cc_e(cpu)) goto L_fn_2F5A7_000015;   /* je 0x0015 */
    if (cc_ne(cpu)) goto L_fn_2F5A7_00001C;  /* jne 0x001C */
L_fn_2F5A7_000015:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7428)); /* mov ax, word ds:[0x7428] */
    flags_cmp16(cpu, cpu->di, cpu->ax);      /* cmp di, ax */
    if (cc_b(cpu)) goto L_fn_2F5A7_000039;   /* jb 0x0039 */
L_fn_2F5A7_00001C:;
    mem_write16(cpu, cpu->ds, 0x7430, (uint16_t)(0x4)); /* mov word ds:[0x7430], 0x4 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7434)); /* mov ax, word ds:[0x7434] */
    { uint16_t _r = cpu->ax | mem_read16(cpu, cpu->ds, 0x7436); flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, word ds:[0x7436] */
    if (cc_e(cpu)) goto L_fn_2F5A7_000036;   /* je 0x0036 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _o=0x7434; uint16_t _s=cpu->ds; push16(cpu,SEG_2EE1); push16(cpu,0xFFFF); dispatch_far(cpu, mem_read16(cpu,_s,(uint16_t)(_o+2)), mem_read16(cpu,_s,_o)); } /* call far word ds:[0x7434] */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
L_fn_2F5A7_000036:;
    goto L_fn_2F5A7_000054;                  /* jmp 0x0054 */
    /* nop */                                /* nop */
L_fn_2F5A7_000039:;
    flags_logic8(cpu, mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0x8); /* test byte es:[di+0x4], 0x8 */
    if (cc_ne(cpu)) goto L_fn_2F5A7_000054;  /* jne 0x0054 */
    push16(cpu, cpu->es);                    /* push es */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->di + 0x2))); /* mov dx, word es:[di+0x2] */
    { int _cf = cf(cpu); cpu->dx = (uint16_t)(flags_sub16(cpu, cpu->dx, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec dx */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    { uint8_t _r = mem_read8(cpu, cpu->es, 0x8) & 0xDF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, 0x8, (uint8_t)(_r)); } /* and byte es:[0x8], 0xDF */
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    { uint8_t _r = mem_read8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4)) & 0xDF; flags_logic8(cpu, _r); mem_write8(cpu, cpu->es, (uint16_t)(cpu->di + 0x4), (uint8_t)(_r)); } /* and byte es:[di+0x4], 0xDF */
L_fn_2F5A7_000054:;
    cpu->es = (uint16_t)(cpu->cx);           /* mov es, cx */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x2F5A7001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        fid_poke16(c.ds, 0x7424, 0x3000);
        fid_poke16(c.ds, 0x7428, 60);
        if (fid_input() % 2) { fid_poke16(c.ds, 0x7434, 0); fid_poke16(c.ds, 0x7436, 0); }
        else { fid_poke16(c.ds, 0x7434, 0x0700); fid_poke16(c.ds, 0x7436, 0x2EE1); }
        uint16_t args[2] = { 0 };
        for (int k = 0; k < 2; k++) args[k] = fid_rand16();
        args[0] = (uint16_t)(5 * (fid_input() % 12));
        args[1] = (i % 5) == 0 ? (uint16_t)fid_rand16() : 0x3000;
        if ((i % 7) == 0) args[0] = (uint16_t)(60 + fid_input() % 20);
        if (args[1] == 0x3000 && args[0] < 0x1000) {
            uint8_t fl = (uint8_t)fid_rand16();
            if (fid_input() % 3 == 0) fl |= 0x08; else fl &= (uint8_t)~0x08;
            fid_poke8(0x3000, (uint16_t)(args[0] + 4), fl);
            fid_poke16(0x3000, (uint16_t)(args[0] + 2), 0x4001);
        }
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x2EE1, ret_ip);
        fid_run(fn_2F5A7_lifted, unlock_handle, &c);
    }
    fid_done("fn_2F5A7");
    return 0;
}

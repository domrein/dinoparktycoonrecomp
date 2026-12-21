/*
 * Fidelity test for detect_video_adapter (fn_1B55B).
 * Far function, no arguments. INT 10h is recorded by the harness and
 * returns scripted registers. detect_tandy_bios fn_1B51C (push cs + near
 * call) is a recording stub. The ROM byte F000:C000 is '!' half the time.
 * Stack is at 8000:F000. Full CPU (including flags), full memory image and
 * event logs compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

void bios_int10(CPU *cpu) { int_handler(cpu, 0x10); }

FID_FAR_STUB(fn_1B51C, 0x1B51C)

void detect_video_adapter(CPU *cpu);
static void fn_1B55B_lifted(CPU *cpu)
{
    cpu->cs = SEG_1B51;
    RECOMP_ENTER("fn_1B55B");
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->es);                    /* push es */
    cpu->ax = (uint16_t)(0x1A00);            /* mov ax, 0x1A00 */
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->al, 0x1A);          /* cmp al, 0x1A */
    if (cc_ne(cpu)) goto L_fn_1B55B_000023;  /* jne 0x0023 */
    flags_cmp8(cpu, cpu->bl, 0xA);           /* cmp bl, 0xA */
    if (cc_ge(cpu)) goto L_fn_1B55B_00001B;  /* jge 0x001B */
    mem_write8(cpu, cpu->ds, 0x5842, (uint8_t)(0x4)); /* mov byte ds:[0x5842], 0x4 */
    goto L_fn_1B55B_00006B;                  /* jmp 0x006B */
    /* nop */                                /* nop */
L_fn_1B55B_00001B:;
    mem_write8(cpu, cpu->ds, 0x5842, (uint8_t)(0x3)); /* mov byte ds:[0x5842], 0x3 */
    goto L_fn_1B55B_00006B;                  /* jmp 0x006B */
    /* nop */                                /* nop */
L_fn_1B55B_000023:;
    cpu->ax = (uint16_t)(0x1200);            /* mov ax, 0x1200 */
    cpu->bx = (uint16_t)(0xFF10);            /* mov bx, 0xFF10 */
    cpu->cl = (uint8_t)(0xF);                /* mov cl, 0xF */
    bios_int10(cpu);                         /* int 0x10 */
    flags_cmp8(cpu, cpu->bh, 0x1);           /* cmp bh, 0x1 */
    if (cc_be(cpu)) goto L_fn_1B55B_000037;  /* jbe 0x0037 */
    flags_cmp8(cpu, cpu->bl, 0x3);           /* cmp bl, 0x3 */
    if (cc_a(cpu)) goto L_fn_1B55B_00003F;   /* ja 0x003F */
L_fn_1B55B_000037:;
    mem_write8(cpu, cpu->ds, 0x5842, (uint8_t)(0x1)); /* mov byte ds:[0x5842], 0x1 */
    goto L_fn_1B55B_00006B;                  /* jmp 0x006B */
    /* nop */                                /* nop */
L_fn_1B55B_00003F:;
    mem_write8(cpu, cpu->ds, 0x5843, (uint8_t)(0x0)); /* mov byte ds:[0x5843], 0x0 */
    push16(cpu, SEG_1B51);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_1B51C(cpu);                           /* call 0xFFC1 */
    flags_cmp8(cpu, cpu->al, 0x0);           /* cmp al, 0x0 */
    if (cc_e(cpu)) goto L_fn_1B55B_000066;   /* je 0x0066 */
    mem_write8(cpu, cpu->ds, 0x5843, (uint8_t)(0x2)); /* mov byte ds:[0x5843], 0x2 */
    cpu->ax = (uint16_t)(0xF000);            /* mov ax, 0xF000 */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    flags_cmp8(cpu, mem_read8(cpu, cpu->es, 0xC000), 0x21); /* cmp byte es:[0xC000], 0x21 */
    if (cc_ne(cpu)) goto L_fn_1B55B_000066;  /* jne 0x0066 */
    mem_write8(cpu, cpu->ds, 0x5842, (uint8_t)(0x2)); /* mov byte ds:[0x5842], 0x2 */
    goto L_fn_1B55B_00006B;                  /* jmp 0x006B */
    /* nop */                                /* nop */
L_fn_1B55B_000066:;
    mem_write8(cpu, cpu->ds, 0x5842, (uint8_t)(0x0)); /* mov byte ds:[0x5842], 0x0 */
L_fn_1B55B_00006B:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x5842)); /* mov al, byte ds:[0x5842] */
    cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

int main(void)
{
    fid_init(0x1B55B0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke8(0xF000, 0xC000, (i & 1) ? 0x21 : (uint8_t)fid_rand());
        fid_far_frame(&c, NULL, 0, 0x1111, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_1B55B_lifted, detect_video_adapter, &c);
    }
    fid_done("fn_1B55B");
    return 0;
}

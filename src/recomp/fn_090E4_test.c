/*
 * Fidelity test for set_video_mode_for_driver (fn_090E4).
 * Near function, no arguments. set_mode_x fn_09078 (near, CS pushed) is
 * a recording stub; INT 10h is recorded by the harness. The video driver
 * byte ds:[0x3C4A] is 0..6, so 1, 2, 3, 4 and the other values all
 * occur. The stack is at 8000:F000. Full CPU (including flags), full
 * memory image and event logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "test/harness.h"
#include "test/callee_stub.h"

void bios_int10(CPU *cpu) { int_handler(cpu, 0x10); }

FID_NEAR_STUB(fn_09078, 0x09078)

void set_video_mode_for_driver(CPU *cpu);
static void fn_090E4_lifted(CPU *cpu)
{
    cpu->cs = SEG_0907;
    RECOMP_ENTER("fn_090E4");
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->es);                    /* push es */
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x2); /* cmp byte ds:[0x3C4A], 0x2 */
    if (cc_ne(cpu)) goto L_fn_090E4_000011;  /* jne 0x0011 */
    cpu->ax = (uint16_t)(0x9);               /* mov ax, 0x9 */
    goto L_fn_090E4_000043;                  /* jmp 0x0043 */
    /* nop */                                /* nop */
L_fn_090E4_000011:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x1); /* cmp byte ds:[0x3C4A], 0x1 */
    if (cc_ne(cpu)) goto L_fn_090E4_00001E;  /* jne 0x001E */
    cpu->ax = (uint16_t)(0xD);               /* mov ax, 0xD */
    goto L_fn_090E4_000043;                  /* jmp 0x0043 */
    /* nop */                                /* nop */
L_fn_090E4_00001E:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x3); /* cmp byte ds:[0x3C4A], 0x3 */
    if (cc_ne(cpu)) goto L_fn_090E4_00002B;  /* jne 0x002B */
    cpu->ax = (uint16_t)(0x13);              /* mov ax, 0x13 */
    goto L_fn_090E4_000043;                  /* jmp 0x0043 */
    /* nop */                                /* nop */
L_fn_090E4_00002B:;
    flags_cmp8(cpu, mem_read8(cpu, cpu->ds, 0x3C4A), 0x4); /* cmp byte ds:[0x3C4A], 0x4 */
    if (cc_ne(cpu)) goto L_fn_090E4_000039;  /* jne 0x0039 */
    push16(cpu, SEG_0907);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_09078(cpu);                           /* call 0xFF94 */
    goto L_fn_090E4_000045;                  /* jmp 0x0045 */
    /* nop */                                /* nop */
L_fn_090E4_000039:;
    cpu->ah = (uint8_t)(0xB);                /* mov ah, 0xB */
    cpu->bx = (uint16_t)(0x100);             /* mov bx, 0x100 */
    bios_int10(cpu);                         /* int 0x10 */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
L_fn_090E4_000043:;
    bios_int10(cpu);                         /* int 0x10 */
L_fn_090E4_000045:;
    cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x090E40001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke8(c.ds, 0x3C4A, (uint8_t)(i % 5 == 4 ? fid_rand() % 7 : fid_rand() % 5));
        fid_near_frame(&c, NULL, 0, (i & 7) == 0 ? 0x1234 : 0xFFFF);
        fid_run(fn_090E4_lifted, set_video_mode_for_driver, &c);
    }
    fid_done("fn_090E4");
    return 0;
}

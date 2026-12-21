/*
 * Fidelity test for map_ems_block (fn_2FB1A).
 * Near routine with register argument DX = block index (0..0x3F,
 * multiples around page boundaries, or random). No callees; INT 67h is
 * the harness's recording int_handler. DS is 0x2000; the EMS handle
 * ds:[0x7467] and page frame ds:[0x7469] are random. The stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event
 * logs compared against a verbatim lifted copy.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#define FID_STUB_031FF
#include "test/harness.h"
#ifdef DINO_DYNAMIC_VGA
int g_vga_w = 320; /* SCREEN_W under DINO_DYNAMIC_VGA */
#endif
#include "test/callee_stub.h"


void map_ems_block(CPU *cpu);

static void fn_2FB1A_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2FB1A");
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->cx);                    /* push cx */
    push16(cpu, cpu->bx);                    /* push bx */
    push16(cpu, cpu->dx);                    /* push dx */
    cpu->bx = (uint16_t)(cpu->dx);           /* mov bx, dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7467)); /* mov dx, word ds:[0x7467] */
    cpu->ax = (uint16_t)(0x4400);            /* mov ax, 0x4400 */
    cpu->cl = (uint8_t)(0x6);                /* mov cl, 0x6 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, cl */
    int_handler(cpu, 0x67);                  /* int 0x67 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x7469)); /* mov ax, word ds:[0x7469] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    { uint16_t _r = cpu->di & 0x3F; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* and di, 0x3F */
    cpu->cl = (uint8_t)(0x8);                /* mov cl, 0x8 */
    { uint16_t _v = cpu->di; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->di = (uint16_t)(_r); } } /* shl di, cl */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->cx = (uint16_t)(pop16(cpu));        /* pop cx */
    cpu->dx = (uint16_t)(pop16(cpu));        /* pop dx */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2FB1A0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x7467, fid_rand16());
        fid_poke16(c.ds, 0x7469, (uint16_t)(0xD000 + fid_rand() % 0x400));
        switch (i % 4) {
        case 0: c.dx = (uint16_t)(fid_rand() % 0x40); break;
        case 1: c.dx = (uint16_t)((fid_rand() % 8) * 0x40 + fid_rand() % 2); break;
        case 2: c.dx = (uint16_t)(0x3F + fid_rand() % 3); break;
        default: c.dx = fid_rand16(); break;
        }
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2FB1A_lifted, map_ems_block, &c);
    }
    fid_done("fn_2FB1A");
    return 0;
}

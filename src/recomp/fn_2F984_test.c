/*
 * Fidelity test for init_block_table (fn_2F984).
 * Near routine with register arguments: SI = descriptor offset in DS,
 * AX = table segment. No callees. DS is 0x2000, the descriptor at a
 * small SI; table size ds:[si+0xA] is 0, small, or up to 0x2000 bytes.
 * The table segment AX is 0x4000.. so the fill stays clear of the stack
 * at 8000:F000. DF random. Full CPU (including flags), full memory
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


void init_block_table(CPU *cpu);

static void fn_2F984_lifted(CPU *cpu)
{
    cpu->cs = SEG_2EE1;
    RECOMP_ENTER("fn_2F984");
    push16(cpu, cpu->bx);                    /* push bx */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xE), (uint16_t)(cpu->ax)); /* mov word ds:[si+0xE], ax */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xA))); /* mov bx, word ds:[si+0xA] */
    cpu->cl = (uint8_t)(0x4);                /* mov cl, 0x4 */
    { uint16_t _v = cpu->bx; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shr bx, cl */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
    push16(cpu, cpu->bx);                    /* push bx */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xE))); /* mov ax, word ds:[si+0xE] */
    cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
    cpu->cx = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->si + 0xA))); /* mov cx, word ds:[si+0xA] */
    { uint16_t _v = cpu->cx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->cx = (uint16_t)(_r); } } /* shr cx, 0x1 */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
    while (cpu->cx != 0) { cpu->cx--;        /* rep stosw */
        mem_write16(cpu, cpu->es, cpu->di, cpu->ax); cpu->di += df(cpu) ? -2 : 2; /* stosw */
    }
    cpu->ax = (uint16_t)(pop16(cpu));        /* pop ax */
    cpu->bx = (uint16_t)(pop16(cpu));        /* pop bx */
    cpu->sp += 2; return;                    /* ret */
}

int main(void)
{
    fid_init(0x2F9840001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.si = (uint16_t)(0x0100 + fid_rand() % 0x1000);
        c.ax = (uint16_t)(0x4000 + fid_rand() % 0x1000);
        uint16_t size;
        switch (i % 5) {
        case 0: size = 0; break;
        case 1: size = 1; break;
        case 2: size = (uint16_t)(fid_rand() % 0x40); break;
        case 3: size = (uint16_t)(fid_rand() % 0x2000); break;
        default: size = (uint16_t)(fid_rand() % 0x800); break;
        }
        fid_poke16(c.ds, (uint16_t)(c.si + 0xA), size);
        fid_near_frame(&c, NULL, 0, 0xFFFF);
        fid_run(fn_2F984_lifted, init_block_table, &c);
    }
    fid_done("fn_2F984");
    return 0;
}

/*
 * Fidelity test for set_icon_state (fn_0BF31).
 * Arguments: icon id and new state. fn_031FF (stack check), fn_0BBB0
 * (icon index), fn_0BA53, fn_0BACC (object record), restore_cursor,
 * draw_park_item, save_under_cursor and fn_0C3F6 are recording stubs.
 * fn_0BBB0 returns -1 or an index 0..11; fn_0BACC returns 3000:0200.
 * The icon id is 9 sometimes; the state word of the record is the new
 * state or not; ds:[0x3C5C] is 0xFFFF or not; ds:[0xAF] is 0, 2 or
 * other.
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

void set_icon_state(CPU *cpu);

FID_FAR_STUB(fn_0BA53, 0x0BA53)
FID_FAR_STUB(fn_06A12, 0x06A12)
FID_FAR_STUB(fn_0BDD6, 0x0BDD6)
FID_FAR_STUB(fn_06939, 0x06939)
FID_FAR_STUB(fn_0C3F6, 0x0C3F6)
static uint16_t g_idx;
void fn_0BBB0(CPU *cpu)
{
    fid_stub(cpu, 0x0BBB0, 1);
    cpu->ax = g_idx;
}
void fn_0BACC(CPU *cpu)
{
    fid_stub(cpu, 0x0BACC, 1);
    cpu->ax = 0x0200;
    cpu->dx = 0x3000;
}

static void fn_0BF31_lifted(CPU *cpu)
{
    cpu->cs = SEG_0B29;
    RECOMP_ENTER("fn_0BF31");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_0BF31_000016;   /* ja 0x0016 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_0BF31_000016:;
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0BBB0(cpu);                           /* call 0xFC7F */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_0BF31_000028;  /* jne 0x0028 */
    goto L_fn_0BF31_0000F2;                  /* jmp 0x00F2 */
L_fn_0BF31_000028:;
    flags_cmp16(cpu, cpu->si, 0x9);          /* cmp si, 0x9 */
    if (cc_ne(cpu)) goto L_fn_0BF31_000033;  /* jne 0x0033 */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov al, byte ss:[bp+0x8] */
    mem_write8(cpu, cpu->ds, 0x6866, (uint8_t)(cpu->al)); /* mov byte ds:[0x6866], al */
L_fn_0BF31_000033:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6EC3))); /* mov ax, word ds:[bx+-0x6EC3] */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* cmp ax, word ss:[bp+0x8] */
    if (cc_ne(cpu)) goto L_fn_0BF31_000048;  /* jne 0x0048 */
    goto L_fn_0BF31_0000F2;                  /* jmp 0x00F2 */
L_fn_0BF31_000048:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    cpu->dx = (uint16_t)(0xA);               /* mov dx, 0xA */
    { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x6EC3), (uint16_t)(cpu->dx)); /* mov word ds:[bx+-0x6EC3], dx */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8)), 0x0); /* cmp word ss:[bp+0x8], 0x0 */
    if (cc_e(cpu)) goto L_fn_0BF31_000063;   /* je 0x0063 */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    goto L_fn_0BF31_000065;                  /* jmp 0x0065 */
L_fn_0BF31_000063:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
L_fn_0BF31_000065:;
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0BA53(cpu);                           /* call 0xFB22 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3C5C), 0xFFFF); /* cmp word ds:[0x3C5C], 0xFFFF */
    if (cc_ne(cpu)) goto L_fn_0BF31_0000F2;  /* jne 0x00F2 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0BACC(cpu);                           /* call 0xFB9B */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_e(cpu)) goto L_fn_0BF31_00009B;   /* je 0x009B */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x2); /* cmp word ds:[0xAF], 0x2 */
    if (cc_e(cpu)) goto L_fn_0BF31_00009B;   /* je 0x009B */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06A12(cpu);                           /* call 0693:00E2 */
L_fn_0BF31_00009B:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, cpu->si);                    /* push si */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0BDD6(cpu);                           /* call 0xFEA5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    push16(cpu, cpu->si);                    /* push si */
    cpu->ax = (uint16_t)(0x3);               /* mov ax, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0BDD6(cpu);                           /* call 0xFEA5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xAF), 0x0); /* cmp word ds:[0xAF], 0x0 */
    if (cc_ne(cpu)) goto L_fn_0BF31_0000D8;  /* jne 0x00D8 */
    push16(cpu, SEG_0B29); push16(cpu, 0xFFFF); /* far call return addr */
    fn_06939(cpu);                           /* call 0693:0009 */
L_fn_0BF31_0000D8:;
    push16(cpu, mem_read16(cpu, cpu->ds, 0x95F5)); /* push word ds:[0x95F5] */
    push16(cpu, mem_read16(cpu, cpu->ds, 0x95F7)); /* push word ds:[0x95F7] */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
    /* nop */                                /* nop */
    push16(cpu, SEG_0B29);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_0C3F6(cpu);                           /* call 0x04C5 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
L_fn_0BF31_0000F2:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

static void setup_args(CPU *c, uint16_t *args, int i)
{
    if (i % 3 == 0) args[0] = 9;
    if (g_idx != 0xFFFF && (i & 1))
        fid_poke16(c->ds, (uint16_t)(0x913D + g_idx * 10), args[1]);
}
int main(void)
{
    fid_init(0x0BF31001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        fid_poke16(c.ds, 0x3DE4, (i & 3) == 0 ? 0x0000 : 0xFFFF);
        g_idx = (i % 5 == 0) ? 0xFFFF : (uint16_t)(fid_rand() % 12);
        fid_poke16(c.ds, 0x3C5C, (i % 3 == 0) ? (uint16_t)fid_rand() : 0xFFFF);
        fid_poke16(c.ds, 0xAF, (uint16_t)(fid_rand() % 4));
        uint16_t args[2] = { 0, 0 };
        for (int k = 0; k < 2; k++) args[k] = fid_rand16();
        setup_args(&c, args, i);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 2, 0x0B29, ret_ip);
        fid_run(fn_0BF31_lifted, set_icon_state, &c);
    }
    fid_done("fn_0BF31");
    return 0;
}

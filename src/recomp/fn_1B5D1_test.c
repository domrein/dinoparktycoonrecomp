/*
 * Fidelity test for show_key_help_message (fn_1B5D1).
 * Far (the lift sets cs = SEG_1A4E), one word argument (id), SI saved.
 * get_string (fn_195ED) is a recording stub returning a scripted DX:AX;
 * show_message_box (fn_13336) is a recording stub.
 * The id cycles through 0..0x0C, 0x63..0x6C and random words (including
 * negative ones), so every arm of the compare tree, all four jump-table
 * entries 0x67..0x6A, and the "no string" exit are covered.
 * ds:[0x3DE4] is 0xFFFF or 0x0100 (stack check fires).
 * The stack is at 8000:F000. Full CPU (including flags), full memory
 * image and event logs compared against a verbatim lifted copy across
 * 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void show_key_help_message(CPU *cpu);

FID_FAR_STUB(fn_195ED, 0x195ED)
FID_FAR_STUB(fn_13336, 0x13336)

static void fn_1B5D1_lifted(CPU *cpu)
{
    cpu->cs = SEG_1A4E;
    RECOMP_ENTER("fn_1B5D1");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_1B5D1_00000F;   /* ja 0x000F */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_1B5D1_00000F:;
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
    flags_cmp16(cpu, cpu->bx, 0x66);         /* cmp bx, 0x66 */
    if (cc_e(cpu)) goto L_fn_1B5D1_000051;   /* je 0x0051 */
    if (cc_g(cpu)) goto L_fn_1B5D1_000038;   /* jg 0x0038 */
    flags_cmp16(cpu, cpu->bx, 0xB);          /* cmp bx, 0xB */
    if (cc_e(cpu)) goto L_fn_1B5D1_00006F;   /* je 0x006F */
    if (cc_g(cpu)) goto L_fn_1B5D1_00002C;   /* jg 0x002C */
    flags_cmp16(cpu, cpu->bx, 0x1);          /* cmp bx, 0x1 */
    if (cc_e(cpu)) goto L_fn_1B5D1_000065;   /* je 0x0065 */
    flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
    if (cc_e(cpu)) goto L_fn_1B5D1_00006A;   /* je 0x006A */
    goto L_fn_1B5D1_000079;                  /* jmp 0x0079 */
L_fn_1B5D1_00002C:;
    flags_cmp16(cpu, cpu->bx, 0x64);         /* cmp bx, 0x64 */
    if (cc_e(cpu)) goto L_fn_1B5D1_000047;   /* je 0x0047 */
    flags_cmp16(cpu, cpu->bx, 0x65);         /* cmp bx, 0x65 */
    if (cc_e(cpu)) goto L_fn_1B5D1_00004C;   /* je 0x004C */
    goto L_fn_1B5D1_000079;                  /* jmp 0x0079 */
L_fn_1B5D1_000038:;
    cpu->bx = (uint16_t)(flags_sub16(cpu, cpu->bx, 0x67)); /* sub bx, 0x67 */
    flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
    if (cc_a(cpu)) goto L_fn_1B5D1_000079;   /* ja 0x0079 */
    { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
    /* jmp word cs:[bx+0x9F]. Table lives in segment 1B5D, right after this
       function's retf, and every target is a mov si still in fn_1B5D1.
       The lift read segment 1A4E and returned, so the push bp / push si
       frame stayed live and these four keys never set si. */
    switch (cpu->bx) {
    case 0: goto L_fn_1B5D1_000056;
    case 2: goto L_fn_1B5D1_00005B;
    case 4: goto L_fn_1B5D1_000060;
    case 6: goto L_fn_1B5D1_000074;
    default: goto L_fn_1B5D1_000079;
    }
L_fn_1B5D1_000047:;
    cpu->si = (uint16_t)(0xF);               /* mov si, 0xF */
    goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
L_fn_1B5D1_00004C:;
    cpu->si = (uint16_t)(0x10);              /* mov si, 0x10 */
    goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
L_fn_1B5D1_000051:;
    cpu->si = (uint16_t)(0x11);              /* mov si, 0x11 */
    goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
L_fn_1B5D1_000056:;
    cpu->si = (uint16_t)(0x12);              /* mov si, 0x12 */
    goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
L_fn_1B5D1_00005B:;
    cpu->si = (uint16_t)(0x13);              /* mov si, 0x13 */
    goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
L_fn_1B5D1_000060:;
    cpu->si = (uint16_t)(0x14);              /* mov si, 0x14 */
    goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
L_fn_1B5D1_000065:;
    cpu->si = (uint16_t)(0x15);              /* mov si, 0x15 */
    goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
L_fn_1B5D1_00006A:;
    cpu->si = (uint16_t)(0x16);              /* mov si, 0x16 */
    goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
L_fn_1B5D1_00006F:;
    cpu->si = (uint16_t)(0x17);              /* mov si, 0x17 */
    goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
L_fn_1B5D1_000074:;
    cpu->si = (uint16_t)(0x18);              /* mov si, 0x18 */
    goto L_fn_1B5D1_00007C;                  /* jmp 0x007C */
L_fn_1B5D1_000079:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
L_fn_1B5D1_00007C:;
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_1B5D1_00009B;   /* je 0x009B */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_1A4E); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_1B5D1_00009B:;
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
    push16(cpu, cpu->di);                    /* push di */
    mem_write8(cpu, cpu->ds, cpu->si, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->si), cpu->bl))); /* add byte ds:[si], bl */
    cpu->di = pop16(cpu); cpu->si = pop16(cpu); cpu->bp = pop16(cpu); (void)pop16(cpu); /* skip SP */ cpu->bx = pop16(cpu); cpu->dx = pop16(cpu); cpu->cx = pop16(cpu); cpu->ax = pop16(cpu); /* popa */
    mem_write8(cpu, cpu->ds, cpu->di, (uint8_t)(flags_add8(cpu, mem_read8(cpu, cpu->ds, cpu->di), cpu->dh))); /* add byte ds:[di], dh */
    fn_1B677(cpu); return;                   /* fallthrough 0x01B677 */
}

int main(void)
{
    fid_init(0x1B5D1001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[1];
        c.ds = 0x2000;
        c.ss = 0x8000;
        c.sp = 0xF000;
        switch (i % 4) {
        case 0: args[0] = (uint16_t)(fid_rand() % 0x0D); break;
        case 1: args[0] = (uint16_t)(0x63 + fid_rand() % 0x0A); break;
        case 2: args[0] = (uint16_t)(0xFFF0 + fid_rand() % 0x10); break;
        default: args[0] = fid_rand16(); break;
        }
        fid_poke16(c.ds, 0x3DE4, (i % 6 == 0) ? 0x0100 : 0xFFFF);
        uint16_t ret_ip = (i & 7) == 0 ? 0x1234 : 0xFFFF;
        fid_far_frame(&c, args, 1, 0x1B5D, ret_ip);
        fid_run(fn_1B5D1_lifted, show_key_help_message, &c);
    }
    fid_done("fn_1B5D1");
    return 0;
}

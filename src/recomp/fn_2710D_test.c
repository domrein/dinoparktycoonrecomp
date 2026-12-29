/*
 * Fidelity test for fn_2710D (picker_screen_event_handler).
 * DS = 0x2000. Two word arguments: ss:[bp+6] control id, ss:[bp+8] event type.
 * BP saved. Event type is 1, 2, 3, 0, 4 or random. Control id is 0x63, 0x64,
 * 0x6D, 0x76, 0x77, 2, 6, 7, 0, -1, 0x8000 or random (signed compares).
 * ds:[0xBB3E] is -1, 0, 1, 0x12, 0x13, 0x14 or random; ds:[0xBB3C] is -1 or
 * random; ds:[0x4742] is 0, 1, 0x14, 0x15, 0x8000 or random; ds:[0xBE44] random.
 * Only the stack check fn_031FF is a stub (no other callees).
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"


void picker_screen_event_handler(CPU *cpu);

static void fn_2710D_lifted(CPU *cpu)
{
    cpu->cs = SEG_2619;
    RECOMP_ENTER("fn_2710D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov dx, word ss:[bp+0x6] */
    cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov bx, word ss:[bp+0x8] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2710D_000014;   /* ja 0x0014 */
    push16(cpu, SEG_2619); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2710D_000014:;
    flags_cmp16(cpu, cpu->bx, 0x3);          /* cmp bx, 0x3 */
    if (cc_e(cpu)) goto L_fn_2710D_00001C;   /* je 0x001C */
    goto L_fn_2710D_0000BE;                  /* jmp 0x00BE */
L_fn_2710D_00001C:;
    flags_cmp16(cpu, cpu->dx, 0x64);         /* cmp dx, 0x64 */
    if (cc_l(cpu)) goto L_fn_2710D_00003D;   /* jl 0x003D */
    flags_cmp16(cpu, cpu->dx, 0x76);         /* cmp dx, 0x76 */
    if (cc_g(cpu)) goto L_fn_2710D_00003D;   /* jg 0x003D */
    mem_write16(cpu, cpu->ds, 0x6A08, (uint16_t)(0xFFFF)); /* mov word ds:[0x6A08], 0xFFFF */
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0xFF9C)); /* add ax, 0xFF9C */
    mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB3E], ax */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_00003D:;
    cpu->ax = (uint16_t)(cpu->dx);           /* mov ax, dx */
    flags_cmp16(cpu, cpu->ax, 0x2);          /* cmp ax, 0x2 */
    if (cc_e(cpu)) goto L_fn_2710D_000051;   /* je 0x0051 */
    flags_cmp16(cpu, cpu->ax, 0x6);          /* cmp ax, 0x6 */
    if (cc_e(cpu)) goto L_fn_2710D_000077;   /* je 0x0077 */
    flags_cmp16(cpu, cpu->ax, 0x7);          /* cmp ax, 0x7 */
    if (cc_e(cpu)) goto L_fn_2710D_0000A0;   /* je 0x00A0 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_000051:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0xFFFF); /* cmp word ds:[0xBB3E], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2710D_00005F;   /* je 0x005F */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3C), 0xFFFF); /* cmp word ds:[0xBB3C], 0xFFFF */
    if (cc_e(cpu)) goto L_fn_2710D_000067;   /* je 0x0067 */
L_fn_2710D_00005F:;
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBE44)); /* mov ax, word ds:[0xBE44] */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(cpu->ax)); /* mov word ds:[0x3C5C], ax */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_000067:;
    mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(0xFFFF)); /* mov word ds:[0xBB3E], 0xFFFF */
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_000077:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0x0); /* cmp word ds:[0xBB3E], 0x0 */
    if (cc_ne(cpu)) goto L_fn_2710D_000094;  /* jne 0x0094 */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(cpu->ax)); /* mov word ds:[0xBB3E], ax */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 0x13); /* cmp word ds:[0xBB3E], 0x13 */
    if (cc_ne(cpu)) goto L_fn_2710D_000098;  /* jne 0x0098 */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB3E] */
    goto L_fn_2710D_000098;                  /* jmp 0x0098 */
    goto L_fn_2710D_000098;                  /* jmp 0x0098 */
L_fn_2710D_000094:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0xBB3E] */
L_fn_2710D_000098:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_0000A0:;
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBB3E), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBB3E] */
    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x4742)); /* mov ax, word ds:[0x4742] */
    { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
    flags_cmp16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0xBB3E)); /* cmp ax, word ds:[0xBB3E] */
    if (cc_g(cpu)) goto L_fn_2710D_0000B4;   /* jg 0x00B4 */
    mem_write16(cpu, cpu->ds, 0xBB3E, (uint16_t)(0x0)); /* mov word ds:[0xBB3E], 0x0 */
L_fn_2710D_0000B4:;
    mem_write16(cpu, cpu->ds, 0x3C5C, (uint16_t)(0x63)); /* mov word ds:[0x3C5C], 0x63 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_0000BE:;
    flags_cmp16(cpu, cpu->bx, 0x1);          /* cmp bx, 0x1 */
    if (cc_ne(cpu)) goto L_fn_2710D_0000D5;  /* jne 0x00D5 */
    flags_cmp16(cpu, cpu->dx, 0x64);         /* cmp dx, 0x64 */
    if (cc_l(cpu)) goto L_fn_2710D_0000E0;   /* jl 0x00E0 */
    flags_cmp16(cpu, cpu->dx, 0x76);         /* cmp dx, 0x76 */
    if (cc_g(cpu)) goto L_fn_2710D_0000E0;   /* jg 0x00E0 */
    mem_write16(cpu, cpu->ds, 0x6A08, (uint16_t)(cpu->dx)); /* mov word ds:[0x6A08], dx */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
    goto L_fn_2710D_0000E0;                  /* jmp 0x00E0 */
L_fn_2710D_0000D5:;
    flags_cmp16(cpu, cpu->bx, 0x2);          /* cmp bx, 0x2 */
    if (cc_ne(cpu)) goto L_fn_2710D_0000E0;  /* jne 0x00E0 */
    mem_write16(cpu, cpu->ds, 0x6A08, (uint16_t)(0xFFFF)); /* mov word ds:[0x6A08], 0xFFFF */
L_fn_2710D_0000E0:;
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (call fn_031FF) or high (no stack check call). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    fid_init(0x2710D0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[2];
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));

        static const uint16_t ids[] = { 0x63, 0x64, 0x6D, 0x76, 0x77, 2, 6, 7, 0, 0xFFFF, 0x8000 };
        static const uint16_t evs[] = { 3, 1, 2, 0, 4 };
        static const uint16_t sels[] = { 0xFFFF, 0, 1, 0x12, 0x13, 0x14 };
        static const uint16_t cnts[] = { 0, 1, 0x14, 0x15, 0x8000 };
        args[0] = (i % 12) == 11 ? fid_rand16() : ids[i % 11];
        args[1] = ((i / 12) % 6) == 5 ? fid_rand16() : evs[(i / 12) % 5];
        fid_poke16(c.ds, 0xBB3E, (i % 7) == 6 ? fid_rand16() : sels[i % 6]);
        fid_poke16(c.ds, 0xBB3C, (i & 1) ? 0xFFFF : fid_rand16());
        fid_poke16(c.ds, 0x4742, ((i / 3) % 6) == 5 ? fid_rand16() : cnts[(i / 3) % 5]);
        fid_poke16(c.ds, 0xBE44, fid_rand16());
        fid_poke16(c.ds, 0x6A08, fid_rand16());
        fid_poke16(c.ds, 0x3C5C, fid_rand16());
        fid_far_frame(&c, args, 2, 0x1111, ret_ip_for(i));
        fid_run(fn_2710D_lifted, picker_screen_event_handler, &c);
    }
    fid_done("fn_2710D");
    return 0;
}

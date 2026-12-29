/*
 * Fidelity test for fn_22964 (office_help_key_handler).
 * DS = 0x2000. One word argument ss:[bp+6]: hovered id, 0 or nonzero.
 * BP, SI and DI saved. ds:[0x3DEE] 0 or nonzero; ds:[0x6254] 9 or other.
 * Callees fn_0BACC, fn_13336, fn_195ED and the stack check fn_031FF are
 * recording stubs. fn_0BACC returns a far pointer in DX:AX; on half the
 * cases it points at 3000:2000 so the +0xA/+0xC reads are in a known
 * record, otherwise the scripted DX:AX is kept. Stack limit low or high;
 * return IP 0xFFFF, 0 and a real IP. Stack is at 8000:F000. Full CPU
 * (including flags), full memory image and event logs compared against a
 * verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

void fn_0BACC(CPU *cpu)
{
    fid_stub(cpu, 0x0BACC, 1);
    if (fid_input() & 1) {
        cpu->ax = 0x2000;
        cpu->dx = 0x3000;
    }
}

FID_FAR_STUB(fn_13336, 0x13336)
FID_FAR_STUB(fn_195ED, 0x195ED)

void office_help_key_handler(CPU *cpu);

static void fn_22964_lifted(CPU *cpu)
{
    cpu->cs = SEG_202C;
    RECOMP_ENTER("fn_22964");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov di, word ss:[bp+0x6] */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_22964_000013;   /* ja 0x0013 */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_22964_000013:;
    cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_e(cpu)) goto L_fn_22964_00001B;   /* je 0x001B */
    goto L_fn_22964_00003A;                  /* jmp 0x003A */
L_fn_22964_00001B:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DEE), 0x0); /* cmp word ds:[0x3DEE], 0x0 */
    if (cc_ne(cpu)) goto L_fn_22964_000027;  /* jne 0x0027 */
    cpu->si = (uint16_t)(0x47);              /* mov si, 0x47 */
    goto L_fn_22964_000061;                  /* jmp 0x0061 */
L_fn_22964_000027:;
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x6254), 0x9); /* cmp word ds:[0x6254], 0x9 */
    if (cc_ne(cpu)) goto L_fn_22964_000033;  /* jne 0x0033 */
    cpu->si = (uint16_t)(0x48);              /* mov si, 0x48 */
    goto L_fn_22964_000061;                  /* jmp 0x0061 */
L_fn_22964_000033:;
    cpu->si = (uint16_t)(0x49);              /* mov si, 0x49 */
    goto L_fn_22964_000061;                  /* jmp 0x0061 */
    goto L_fn_22964_000061;                  /* jmp 0x0061 */
L_fn_22964_00003A:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->di);                    /* push di */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_0BACC(cpu);                           /* call 0B29:083C */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
    cpu->es = (uint16_t)(cpu->dx);           /* mov es, dx */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xC))); /* push word es:[bx+0xC] */
    push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0xA))); /* push word es:[bx+0xA] */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_22964_000061:;
    flags_cmp16(cpu, cpu->si, 0xFFFF);       /* cmp si, 0xFFFF */
    if (cc_e(cpu)) goto L_fn_22964_000080;   /* je 0x0080 */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->dx ^ cpu->dx; flags_logic16(cpu, _r); cpu->dx = (uint16_t)(_r); } /* xor dx, dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_195ED(cpu);                           /* call 195E:000D */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, SEG_202C); push16(cpu, 0xFFFF); /* far call return addr */
    fn_13336(cpu);                           /* call 10AE:2856 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
L_fn_22964_000080:;
    cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
}

/* Return IP for case i: 0xFFFF, 0, or a real IP. */
static uint16_t ret_ip_for(int i)
{
    return (i & 7) == 0 ? 0x1234 : ((i & 7) == 1 ? 0 : 0xFFFF);
}

/* Stack limit: low (no stack check call) or high (call fn_031FF). */
static uint16_t stack_lim_for(int i)
{
    return (i & 3) == 0 ? 0x0000 : 0xFFFF;
}

int main(void)
{
    fid_init(0x229640001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        uint16_t args[1];
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        args[0] = (i & 1) ? 0 : (uint16_t)(1 + (fid_rand() % 0x200));
        fid_poke16(c.ds, 0x3DEE, (i & 2) ? 0 : (uint16_t)(1 + (fid_rand() % 9)));
        fid_poke16(c.ds, 0x6254, (i & 4) ? 9 : (uint16_t)(fid_rand() % 9));
        fid_poke16(0x3000, 0x200A, fid_rand16());
        fid_poke16(0x3000, 0x200C, fid_rand16());
        fid_far_frame(&c, args, 1, 0x1111, ret_ip_for(i));
        fid_run(fn_22964_lifted, office_help_key_handler, &c);
    }
    fid_done("fn_22964");
    return 0;
}

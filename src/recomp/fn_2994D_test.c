/*
 * Fidelity test for fn_2994D (read_save_slot_name).
 * DS = 0x2000. Frame with five word arguments: dest offset/segment, file
 * name offset/segment, slot byte; half the cases use the (CS, 0xFFFF) frame
 * of its near caller. dest points into DS:0x4000, the file name into
 * DS:0x5000. The slot byte array pointer ds:[0xBF36] is DS:0x6000 and
 * ds:[0xBF3A] is 0..0x63 or random.
 * is_valid_save_file (fn_29462, near), open_file, seek_file, read_file,
 * close_file, far_strlen_or_zero and the stack check fn_031FF are recording
 * stubs. is_valid_save_file returns 0 half the time. read_file writes 0x1E
 * random bytes to dest; far_strlen_or_zero returns a small length. On odd
 * cases the callees rewrite ds:[0xBF3A] (kept small) or the slot array
 * pointer sometimes (re-read after the calls).
 * Stack limit low or high; return IP 0xFFFF, 0 and a real IP. Stack is at
 * 8000:F000. Full CPU (including flags), full memory image and event logs
 * compared against a verbatim lifted copy across 4000 cases.
 */
#include "gen/recomp_all.h"
#define FID_STUB_031FF
#include "test/harness.h"
#include "test/callee_stub.h"

static int g_mutate;

static void maybe_rewrite(CPU *cpu)
{
    if (g_mutate && (fid_input() & 1)) {
        if (fid_input() & 1)
            mem_write16(cpu, 0x2000, 0xBF3A, (uint16_t)(fid_input() % 0x64));
        else
            mem_write16(cpu, 0x2000, 0xBF36, (uint16_t)(0x6000 + (fid_input() % 0x10)));
    }
}

void fn_29462(CPU *cpu)
{
    fid_stub(cpu, 0x29462, 0);
    cpu->ax = (uint16_t)((fid_input() & 1) ? 0 : (1 + fid_input() % 5));
    maybe_rewrite(cpu);
}

void fn_196CF(CPU *cpu) { fid_stub(cpu, 0x196CF, 1); maybe_rewrite(cpu); }
void fn_19801(CPU *cpu) { fid_stub(cpu, 0x19801, 1); maybe_rewrite(cpu); }
void fn_1972E(CPU *cpu) { fid_stub(cpu, 0x1972E, 1); maybe_rewrite(cpu); }

void fn_19767(CPU *cpu)
{
    uint16_t off = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 4));
    uint16_t seg = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->sp + 6));
    fid_stub(cpu, 0x19767, 1);
    for (uint16_t k = 0; k < 0x1E; k++)
        mem_write8(cpu, seg, (uint16_t)(off + k), (uint8_t)('A' + fid_input() % 26));
    maybe_rewrite(cpu);
}

void fn_05EE3(CPU *cpu)
{
    fid_stub(cpu, 0x05EE3, 1);
    cpu->ax = (uint16_t)(fid_input() % 0x1F);
    maybe_rewrite(cpu);
}

void read_save_slot_name(CPU *cpu);

static void fn_2994D_lifted(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2994D");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
    if (cc_a(cpu)) goto L_fn_2994D_000012;   /* ja 0x0012 */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_031FF(cpu);                           /* call 0000:31FF */
L_fn_2994D_000012:;
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, SEG_28FF);                   /* push cs */
    push16(cpu, 0xFFFF);                     /* near call return addr */
    fn_29462(cpu);                           /* call 0xFB15 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
    if (cc_ne(cpu)) goto L_fn_2994D_000026;  /* jne 0x0026 */
    goto L_fn_2994D_0000AE;                  /* jmp 0x00AE */
L_fn_2994D_000026:;
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x7051);            /* mov ax, 0x7051 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_196CF(cpu);                           /* call 195E:00EF */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    cpu->dx = (uint16_t)(0x6);               /* mov dx, 0x6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->dx);                    /* push dx */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19801(cpu);                           /* call 195E:0221 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->ax = (uint16_t)(0x1E);              /* mov ax, 0x1E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_19767(cpu);                           /* call 195E:0187 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xC)); /* add sp, 0xC */
    { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp + 0x6) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+0x6] */
    mem_write8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x1E), (uint8_t)(0x0)); /* mov byte es:[bx+0x1E], 0x0 */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_1972E(cpu);                           /* call 195E:014E */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    { uint16_t _o = mem_read16(cpu, cpu->ds, 0xBF36); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0xBF36 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0xBF36] */
    cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, mem_read16(cpu, cpu->ds, 0xBF3A))); /* add bx, word ds:[0xBF3A] */
    cpu->al = (uint8_t)(mem_read8(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xE))); /* mov al, byte ss:[bp+0xE] */
    mem_write8(cpu, cpu->es, cpu->bx, (uint8_t)(cpu->al)); /* mov byte es:[bx], al */
    { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0xBF3A, (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ds, 0xBF3A), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc word ds:[0xBF3A] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
    push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
    fn_05EE3(cpu);                           /* call 0000:5EE3 */
    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
    cpu->si = (uint16_t)(cpu->ax);           /* mov si, ax */
    goto L_fn_2994D_0000B1;                  /* jmp 0x00B1 */
L_fn_2994D_0000AE:;
    cpu->si = (uint16_t)(0xFFFF);            /* mov si, 0xFFFF */
L_fn_2994D_0000B1:;
    cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
    cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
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
    fid_init(0x2994D0001ull);
    for (int i = 0; i < 4000; i++) {
        CPU c = fid_random_cpu();
        c.ss = 0x8000;
        c.sp = 0xF000;
        c.ds = 0x2000;
        g_mutate = i & 1;
        fid_poke16(c.ds, 0x3DE4, stack_lim_for(i));
        fid_poke16(c.ds, 0xBF36, 0x6000);
        fid_poke16(c.ds, 0xBF38, 0x2000);
        fid_poke16(c.ds, 0xBF3A, (i % 5) == 4 ? fid_rand16() : (uint16_t)(i % 0x64));
        uint16_t args[5];
        args[0] = 0x4000;
        args[1] = 0x2000;
        args[2] = 0x5000;
        args[3] = 0x2000;
        args[4] = (i % 3) == 0 ? fid_rand16() : (uint16_t)(i % 100);
        if (i & 1)
            fid_far_frame(&c, args, 5, 0x28FF, 0xFFFF);
        else
            fid_far_frame(&c, args, 5, 0x1111, ret_ip_for(i));
        fid_run(fn_2994D_lifted, read_save_slot_name, &c);
    }
    fid_done("fn_2994D");
    return 0;
}

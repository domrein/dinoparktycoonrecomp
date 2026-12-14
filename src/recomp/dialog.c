/*
 * set_control (linear 0x13712).
 *
 * Far call. The frame dispatch_far pushed is:
 *   sp+0 return IP, sp+2 return CS,
 *   sp+4 control id, sp+6 value low, sp+8 value high.
 * The caller drops those six argument bytes.
 *
 * SI and BP come back. DI is left alone. A missing id returns AX:DX
 * of 0. Otherwise AX:DX is whatever the control handler returned.
 * The handler is the far pointer at ds:[type * 4 + DG_CTRLS], and the
 * message it receives is 0x35, the set-value message. The value is
 * the dword the caller pushed: a count for a checkbox, a string for
 * the volume readout.
 *
 * The eight-byte frame holds the control pointer and the handler's
 * AX:DX. Nothing reads them back. They stay so the stack matches
 * while the handler runs.
 */
#include "gen/recomp_all.h"

#define MSG_SET 0x35

static void dialog_retf(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

/* shl bx, 2. Count 2 shifts bit 14 into CF. The lift also sets OF
 * from the result's top bit, and that is what the handler sees. */
static uint16_t shl2(CPU *cpu, uint16_t v)
{
    uint16_t r = (uint16_t)(v << 2);
    int cf = (v >> 14) & 1;
    cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF))
        | (cf ? FLAG_CF : 0)
        | ((((r >> 15) & 1) ^ cf) ? FLAG_OF : 0);
    flags_shift16(cpu, r);
    return r;
}

void set_control(CPU *cpu)
{
    cpu->cs = SEG_10AE;
    RECOMP_ENTER("set_control");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 8));
    push16(cpu, cpu->si);

    flags_cmp16(cpu, mem_read16(cpu, cpu->ds, DG_STACK_LIM), cpu->sp);
    if (!cc_a(cpu)) {
        push16(cpu, SEG_10AE);
        push16(cpu, 0xFFFF);
        fn_031FF(cpu);
    }

    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6)));
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    fn_1273E(cpu);
    cpu->sp = (uint16_t)(cpu->sp + 2);

    cpu->si = cpu->ax;
    if (cpu->si == 0xFFFF) {
        cpu->dx = 0;
        cpu->ax = 0;
        flags_logic16(cpu, 0);
        cpu->si = pop16(cpu);
        cpu->sp = cpu->bp;
        cpu->bp = pop16(cpu);
        dialog_retf(cpu);
        return;
    }

    /* Control records are 0x16 bytes, starting 0xE into the dialog. */
    uint16_t seg = mem_read16(cpu, cpu->ds, (uint16_t)(DG_DIALOG + 2));
    uint16_t off = mem_read16(cpu, cpu->ds, DG_DIALOG);
    off = (uint16_t)(off + (uint16_t)(cpu->si * 0x16) + 0x0E);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 2), seg);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 4), off);

    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA)));
    push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 8)));
    cpu->ax = MSG_SET;
    cpu->dx = seg;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->dx);
    push16(cpu, off);

    cpu->es = seg;
    cpu->bx = mem_read16(cpu, cpu->es, off);
    cpu->cl = 2;
    cpu->bx = shl2(cpu, cpu->bx);

    uint16_t slot = (uint16_t)(cpu->bx + DG_CTRLS);
    push16(cpu, SEG_10AE);
    push16(cpu, 0xFFFF);
    dispatch_far(cpu,
        mem_read16(cpu, cpu->ds, (uint16_t)(slot + 2)),
        mem_read16(cpu, cpu->ds, slot));

    cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA));
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 6), cpu->dx);
    mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 8), cpu->ax);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    dialog_retf(cpu);
}

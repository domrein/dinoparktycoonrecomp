/*
 * set_plane_stride.c - cleaned body of fn_0B099 (linear 0x0B099).
 *
 * Far call, one word argument: the screen width (callers pass 0x140 or
 * 0x280). Stores it at cs:[0x2C] in segment 091D, the plane stride. When
 * the video-mode word ds:[0xA27E] is nonzero, the width is shifted right
 * by 2 first (Mode X: bytes in one plane). retf: SP += 4. The caller then
 * drops the argument with add sp, 2.
 *
 * AX comes back equal to the stored stride. Callers that write AL and then
 * push AX keep the high byte (fn_0F033, fn_12D5F, fn_1B793, fn_1D253,
 * fn_1F360, fn_22A6D, fn_23373). BX comes back as the mode word. DS, ES,
 * SI, DI, and BP are restored. CX and DX are not touched. Flags are not
 * read: every site's next instruction is add sp, 2. They still match the
 * lift. See docs/examples/fn_0B099.md.
 *
 * The name set_plane_stride is inferred from that write. There is no symbol
 * and no debug info. fn_0B099 stays as a one-line shim; the dispatch entry
 * for 0x0B099 points at set_plane_stride.
 */
#include "gen/recomp_all.h"

// Old lifted code (src/recomp/gen/recomp_006.c), kept for review:
//
// void fn_0B099(CPU *cpu)
// {
//     cpu->cs = SEG_091D;
//     RECOMP_ENTER("fn_0B099");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     push16(cpu, cpu->es);                    /* push es */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3020);            /* mov ax, 0x3020 */
//     cpu->ds = (uint16_t)(cpu->ax);           /* mov ds, ax */
//     cpu->es = (uint16_t)(cpu->ax);           /* mov es, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov ax, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA27E)); /* mov bx, word ds:[0xA27E] */
//     { uint16_t _r = cpu->bx | cpu->bx; flags_logic16(cpu, _r); cpu->bx = (uint16_t)(_r); } /* or bx, bx */
//     if (cc_ne(cpu)) goto L_fn_0B099_00001C;  /* jne 0x001C */
//     goto L_fn_0B099_000020;                  /* jmp 0x0020 */
//     /* nop */                                /* nop */
//     L_fn_0B099_00001C:;
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v >> _c); int _cf = (_c <= 16) ? ((_v >> (_c - 1)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | (((_v >> (16 - 1)) & 1) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shr ax, 0x1 */
//     L_fn_0B099_000020:;
//     mem_write16(cpu, SEG_091D, 0x2C, (uint16_t)(cpu->ax)); /* mov word cs:[0x2C], ax */
//     cpu->ds = (uint16_t)(pop16(cpu));        /* pop ds */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->es = (uint16_t)(pop16(cpu));        /* pop es */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* shr ax, 1 as the lift runs it. CF is the bit shifted out, OF is the old
 * top bit, SF/ZF/PF come from the result. AF and DF are not written. */
static void shr_ax_1(CPU *cpu)
{
    uint16_t value = cpu->ax;
    uint16_t result = (uint16_t)(value >> 1);
    int carry = value & 1;
    cpu->flags = (uint16_t)((cpu->flags & ~(FLAG_CF | FLAG_OF)) |
                            (carry ? FLAG_CF : 0) |
                            ((value & 0x8000) ? FLAG_OF : 0));
    flags_shift16(cpu, result);
    cpu->ax = result;
}

/* retf, as the lift runs it. A real return address goes to dispatch; the
 * 0xFFFF marker a lifted far call pushes, and 0, do not. */
static void retf(CPU *cpu)
{
    uint16_t ip = pop16(cpu);
    uint16_t cs = pop16(cpu);
    if (ip != 0xFFFF && ip != 0)
        recomp_dispatch(cpu, cs, ip);
}

void set_plane_stride(CPU *cpu)
{
    cpu->cs = SEG_091D;
    RECOMP_ENTER("set_plane_stride");

    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    push16(cpu, cpu->es);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    push16(cpu, cpu->ds);

    /* DGROUP. The image moves 0x3020 through AX and also loads ES. AX is
     * replaced by the width before the return, and ES is popped unread, so
     * neither store is visible to the caller. */
    cpu->ds = 0x3020;

    cpu->ax = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 6));
    cpu->bx = mem_read16(cpu, cpu->ds, 0xA27E);
    /* or bx, bx. BX is unchanged. The flags survive only when BX is zero;
     * a nonzero mode word takes the shifts, which replace them. */
    flags_logic16(cpu, cpu->bx);

    if (cpu->bx != 0) {
        shr_ax_1(cpu);
        shr_ax_1(cpu);
    }

    mem_write16(cpu, SEG_091D, 0x2C, cpu->ax);

    cpu->ds = (uint16_t)pop16(cpu);
    cpu->di = (uint16_t)pop16(cpu);
    cpu->si = (uint16_t)pop16(cpu);
    cpu->es = (uint16_t)pop16(cpu);
    cpu->bp = (uint16_t)pop16(cpu);
    retf(cpu);
}

/* 0x0B099: the address symbol, a one-line shim for the existing call sites. */
void fn_0B099(CPU *cpu) { set_plane_stride(cpu); }

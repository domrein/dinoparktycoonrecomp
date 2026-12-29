/*
 * shift_ledger_entries.c - cleaned body of fn_2C7E2 (linear 0x2C7E2, 28FF:37F2).
 *
 * Near call (push cs / call) from year_end_tax_and_ledger_shift (fn_2C849),
 * 15 times. Arguments: far pointer ss:[bp+6]/ss:[bp+8], entry size
 * ss:[bp+0xA]. Frame of 4 bytes (moving pointer bp-4/bp-2). SI (size) and
 * DI (counter) saved. Stack check.
 *
 *   p = base + 4 * size
 *   4 times: copy size bytes from p - size to p (fn_04FB8); p -= size
 *   zero size bytes at base (fn_05000)
 *   So entries 3..0 move to 4..1 and entry 0 is cleared.
 *
 * The name shift_ledger_entries is inferred from behavior. fn_2C7E2 is a
 * one-line shim.
 *
 * src/recomp/fn_2C7E2_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_2C7E2(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_2C7E2");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov si, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_2C7E2_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_2C7E2_000016:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->cl = (uint8_t)(0x2);                /* mov cl, 0x2 */
//     { uint16_t _v = cpu->ax; uint8_t _c = (cpu->cl) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->ax = (uint16_t)(_r); } } /* shl ax, cl */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* mov dx, word ss:[bp+0x8] */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov bx, word ss:[bp+0x6] */
//     cpu->bx = (uint16_t)(flags_add16(cpu, cpu->bx, cpu->ax)); /* add bx, ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->bx)); /* mov word ss:[bp+-0x4], bx */
//     cpu->di = (uint16_t)(0x4);               /* mov di, 0x4 */
//     goto L_fn_2C7E2_00004B;                  /* jmp 0x004B */
// L_fn_2C7E2_00002F:;
//     push16(cpu, cpu->si);                    /* push si */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov ax, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, cpu->si)); /* sub ax, si */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* push word ss:[bp+-0x2] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* push word ss:[bp+-0x4] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_04FB8(cpu);                           /* call 0000:4FB8 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), cpu->si))); /* sub word ss:[bp+-0x4], si */
//     { int _cf = cf(cpu); cpu->di = (uint16_t)(flags_sub16(cpu, cpu->di, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec di */
// L_fn_2C7E2_00004B:;
//     { uint16_t _r = cpu->di | cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* or di, di */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_2C7E2_00002F;   /* jg 0x002F */
//     push16(cpu, cpu->si);                    /* push si */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_OFF    0x6
#define ARG_SEG    0x8
#define ARG_SIZE   0xA
#define LOCAL_SEG  (-0x2)
#define LOCAL_OFF  (-0x4)

/* Linear 0x2C7E2. */
void shift_ledger_entries(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_2C7E2");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, 0x4); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->si = bp16(cpu, ARG_SIZE);
    stack_check(cpu, SEG_28FF);

    /* p = base + 4 * size */
    cpu->ax = cpu->si;
    cpu->cl = 0x2;
    cpu->ax = shl16(cpu, cpu->ax, cpu->cl);
    cpu->dx = bp16(cpu, ARG_SEG);
    cpu->bx = bp16(cpu, ARG_OFF);
    cpu->bx = flags_add16(cpu, cpu->bx, cpu->ax);
    set_bp16(cpu, LOCAL_SEG, cpu->dx);
    set_bp16(cpu, LOCAL_OFF, cpu->bx);
    cpu->di = 0x4;
    for (;;) {
        cpu->di = logic16(cpu, cpu->di | cpu->di);
        RECOMP_TICK(cpu);
        if (!cc_g(cpu))
            break;
        /* Copy entry p - size to entry p. */
        push16(cpu, cpu->si);
        cpu->ax = bp16(cpu, LOCAL_OFF);
        cpu->ax = flags_sub16(cpu, cpu->ax, cpu->si);
        push16(cpu, bp16(cpu, LOCAL_SEG));
        push16(cpu, cpu->ax);
        push16(cpu, bp16(cpu, LOCAL_SEG));
        push16(cpu, bp16(cpu, LOCAL_OFF));
        far_call(cpu, SEG_28FF, fn_04FB8);    /* copy bytes */
        pop_args(cpu, 0xA);
        set_bp16(cpu, LOCAL_OFF, flags_sub16(cpu, bp16(cpu, LOCAL_OFF), cpu->si));
        cpu->di = dec16(cpu, cpu->di);
    }
    /* Clear entry 0. */
    push16(cpu, cpu->si);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, bp16(cpu, ARG_SEG));
    push16(cpu, bp16(cpu, ARG_OFF));
    far_call(cpu, SEG_28FF, fn_05000);        /* memset */
    pop_args(cpu, 0x8);
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);
}

/* 0x2C7E2: address shim for existing call sites. */
void fn_2C7E2(CPU *cpu) { shift_ledger_entries(cpu); }

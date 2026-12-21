/*
 * save_name_is_unique.c - cleaned body of fn_294F3 (linear 0x294F3).
 *
 * Near call (push cs / call near), entry 28FF:0503. Arguments
 * ss:[bp+0x6]:[bp+0x8]: far pointer to the save name. Frame of 4 bytes:
 * current entry pointer at [bp-4]. SI and DI saved. Called from
 * fn_2954F (save/load dialog handling) in save mode.
 *
 *   DI = 1; walk the far name pointers ds:[0xBF3E] far, 4 bytes each
 *   for SI = 0; ds:[0xBF3A] - 1 > SI (signed); SI++:
 *     strcmp(entry[SI], name) == 0: DI = 0, stop
 *   return DI
 *
 * The last list entry (the "Untitled" slot in save mode) is not compared.
 *
 * The name save_name_is_unique is inferred from behavior. fn_294F3 is kept as a one-line shim.
 *
 * src/recomp/fn_294F3_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_013.c (verbatim): */
// void fn_294F3(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_294F3");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_294F3_000013;   /* ja 0x0013 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_294F3_000013:;
//     cpu->di = (uint16_t)(0x1);               /* mov di, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF40)); /* mov ax, word ds:[0xBF40] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF3E)); /* mov dx, word ds:[0xBF3E] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     { uint16_t _r = cpu->si ^ cpu->si; flags_logic16(cpu, _r); cpu->si = (uint16_t)(_r); } /* xor si, si */
//     goto L_fn_294F3_00004C;                  /* jmp 0x004C */
// L_fn_294F3_000027:;
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* push word es:[bx+0x2] */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E49(cpu);                           /* call 0000:5E49 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_294F3_000047;  /* jne 0x0047 */
//     { uint16_t _r = cpu->di ^ cpu->di; flags_logic16(cpu, _r); cpu->di = (uint16_t)(_r); } /* xor di, di */
//     goto L_fn_294F3_000054;                  /* jmp 0x0054 */
// L_fn_294F3_000047:;
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(flags_add16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)), 0x4))); /* add word ss:[bp+-0x4], 0x4 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_294F3_00004C:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBF3A)); /* mov ax, word ds:[0xBF3A] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     flags_cmp16(cpu, cpu->ax, cpu->si);      /* cmp ax, si */
//     RECOMP_TICK(cpu);
//     if (cc_g(cpu)) goto L_fn_294F3_000027;   /* jg 0x0027 */
// L_fn_294F3_000054:;
//     cpu->ax = (uint16_t)(cpu->di);           /* mov ax, di */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

/* Arguments (far frame) */
#define ARG_NAME_OFF        0x6         /* far pointer to the save name: offset */
#define ARG_NAME_SEG        0x8         /* far pointer to the save name: segment */

/* Frame slots */
#define FRAME_LOCALS        0x4
#define LOCAL_ENTRY_SEG     (-0x2)      /* current entry of the name pointer array: segment */
#define LOCAL_ENTRY_OFF     (-0x4)      /* current entry of the name pointer array: offset */

/* DGROUP globals */
#define SAVE_COUNT          0xBF3A      /* number of entries in the save list */
#define SAVE_NAMES_SEG      0xBF40      /* far pointer to the array of far name pointers: segment */
#define SAVE_NAMES_OFF      0xBF3E      /* far pointer to the array of far name pointers: offset */

#define LES_ENTRY(cpu) do { (cpu)->bx = bp16((cpu), LOCAL_ENTRY_OFF); (cpu)->es = bp16((cpu), LOCAL_ENTRY_SEG); } while (0)

/* Linear 0x294F3. */
void save_name_is_unique(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_294F3");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    stack_check(cpu, SEG_28FF);

    /* DI = result (1 = unique); ENTRY = ds:[0xBF3E] far; SI = index */
    cpu->di = 1;
    cpu->ax = mem_read16(cpu, cpu->ds, SAVE_NAMES_SEG);
    cpu->dx = mem_read16(cpu, cpu->ds, SAVE_NAMES_OFF);
    set_bp16(cpu, LOCAL_ENTRY_SEG, cpu->ax);
    set_bp16(cpu, LOCAL_ENTRY_OFF, cpu->dx);
    cpu->si = logic16(cpu, 0); /* xor si, si */
    for (;;) {
        /* while SAVE_COUNT - 1 > SI (signed) */
        cpu->ax = mem_read16(cpu, cpu->ds, SAVE_COUNT);
        cpu->ax = dec16(cpu, cpu->ax);
        flags_cmp16(cpu, cpu->ax, cpu->si);
        RECOMP_TICK(cpu);
        if (!cc_g(cpu)) {
            break;
        }
        push16(cpu, bp16(cpu, ARG_NAME_SEG));
        push16(cpu, bp16(cpu, ARG_NAME_OFF));
        LES_ENTRY(cpu);
        push16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)));
        push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));
        far_call(cpu, SEG_28FF, fn_05E49); /* strcmp */
        pop_args(cpu, 0x8);
        cpu->ax = or16(cpu, cpu->ax, cpu->ax); /* or ax, ax */
        if (cc_e(cpu)) {
            cpu->di = logic16(cpu, 0); /* xor di, di */
            break;
        }
        set_bp16(cpu, LOCAL_ENTRY_OFF, flags_add16(cpu, bp16(cpu, LOCAL_ENTRY_OFF), 0x4));
        cpu->si = inc16(cpu, cpu->si);
    }

    cpu->ax = cpu->di;
    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x294F3: address shim for existing call sites. */
void fn_294F3(CPU *cpu) { save_name_is_unique(cpu); }

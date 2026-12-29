/*
 * reload_view_level.c - cleaned body of fn_0DC9E (linear 0x0DC9E).
 *
 * Far, entry 0D88:041E. Arguments: far file name [bp+6]:[bp+8] and a
 * word [bp+0xA]. BP, SI, DI saved; 4 bytes of locals: the saved font
 * pointer DG_FONT (ds:[0x97FB]:ds:[0x97F9]) at [bp-4]. Stack check. No
 * direct call, jump or data pointer to this entry was found in
 * DINOPARK.EXE.
 *
 * Loads a view level over the top of the current one (inferred):
 *   - save DG_FONT;
 *   - if the word argument is -1: ds:[0xA0E2] = ds:[0xA16C];
 *     else ds:[0xA0E2] = ds:0xA202[level count ds:[0x3F60]] + argument;
 *   - for SI = ds:[0xA16C] while SI < ds:[0xA0E2] (signed): clear the
 *     handle dword at +0x15 of the 0x19-byte entry SI (ds:0x591);
 *   - load_view_level (fn_0D885)(name);
 *   - level count ds:[0x3F60]--;
 *   - restore DG_FONT.
 *
 * The name reload_view_level is inferred from behavior. fn_0DC9E is a
 * one-line shim.
 *
 * src/recomp/fn_0DC9E_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

// Old lifted code (src/recomp/gen/recomp_007.c), kept for review:
//
// void fn_0DC9E(CPU *cpu)
// {
//     cpu->cs = SEG_0D88;
//     RECOMP_ENTER("fn_0DC9E");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x4)); /* sub sp, 0x4 */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->di = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* mov di, word ss:[bp+0xA] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_0DC9E_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_0D88); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_0DC9E_000016:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97FB)); /* mov ax, word ds:[0x97FB] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov dx, word ds:[0x97F9] */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x2], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x4], dx */
//     flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
//     if (cc_e(cpu)) goto L_fn_0DC9E_000039;   /* je 0x0039 */
//     cpu->bx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov bx, word ds:[0x3F60] */
//     { uint16_t _v = cpu->bx; uint8_t _c = (0x1) & 0x1F; if (_c) { uint16_t _r = (_c >= 16) ? 0 : (uint16_t)(_v << _c); int _cf = (_c <= 16) ? ((_v >> (16 - _c)) & 1) : 0; cpu->flags = (cpu->flags & ~(FLAG_CF | FLAG_OF)) | (_cf ? FLAG_CF : 0) | ((((_r >> (16 - 1)) & 1) ^ _cf) ? FLAG_OF : 0); flags_shift16(cpu, _r); cpu->bx = (uint16_t)(_r); } } /* shl bx, 0x1 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx - 0x5DFE))); /* mov ax, word ds:[bx+-0x5DFE] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, cpu->di)); /* add ax, di */
//     mem_write16(cpu, cpu->ds, 0xA0E2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA0E2], ax */
//     goto L_fn_0DC9E_00003F;                  /* jmp 0x003F */
// L_fn_0DC9E_000039:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16C)); /* mov ax, word ds:[0xA16C] */
//     mem_write16(cpu, cpu->ds, 0xA0E2, (uint16_t)(cpu->ax)); /* mov word ds:[0xA0E2], ax */
// L_fn_0DC9E_00003F:;
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ds, 0xA16C)); /* mov si, word ds:[0xA16C] */
//     goto L_fn_0DC9E_00005B;                  /* jmp 0x005B */
// L_fn_0DC9E_000045:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->dx = (uint16_t)(0x19);              /* mov dx, 0x19 */
//     { int32_t _r = (int32_t)(int16_t)cpu->ax * (int16_t)cpu->dx; cpu->ax = (uint16_t)_r; cpu->dx = (uint16_t)((uint32_t)_r >> 16); cpu->flags = (cpu->flags & ~(FLAG_CF|FLAG_OF)) | ((uint32_t)_r != (uint32_t)(int32_t)(int16_t)_r ? FLAG_CF|FLAG_OF : 0); } /* imul dx */
//     cpu->bx = (uint16_t)(cpu->ax);           /* mov bx, ax */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x593), (uint16_t)(0x0)); /* mov word ds:[bx+0x593], 0x0 */
//     mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + 0x591), (uint16_t)(0x0)); /* mov word ds:[bx+0x591], 0x0 */
//     { int _cf = cf(cpu); cpu->si = (uint16_t)(flags_add16(cpu, cpu->si, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc si */
// L_fn_0DC9E_00005B:;
//     flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, 0xA0E2)); /* cmp si, word ds:[0xA0E2] */
//     RECOMP_TICK(cpu);
//     if (cc_l(cpu)) goto L_fn_0DC9E_000045;   /* jl 0x0045 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_0D88);                   /* push cs */
//     push16(cpu, 0xFFFF);                     /* near call return addr */
//     fn_0D885(cpu);                           /* call 0xFBE7 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     { int _cf = cf(cpu); mem_write16(cpu, cpu->ds, 0x3F60, (uint16_t)(flags_sub16(cpu, mem_read16(cpu, cpu->ds, 0x3F60), 1))); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec word ds:[0x3F60] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2))); /* mov ax, word ss:[bp+-0x2] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4))); /* mov dx, word ss:[bp+-0x4] */
//     mem_write16(cpu, cpu->ds, 0x97FB, (uint16_t)(cpu->ax)); /* mov word ds:[0x97FB], ax */
//     mem_write16(cpu, cpu->ds, 0x97F9, (uint16_t)(cpu->dx)); /* mov word ds:[0x97F9], dx */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_NAME_OFF   0x6
#define ARG_NAME_SEG   0x8
#define ARG_INDEX      0xA
#define LOCAL_FONT_OFF (-0x4)
#define LOCAL_FONT_SEG (-0x2)
#define FRAME_LOCALS   0x4
#define DG_FONT_OFF    0x97F9
#define DG_FONT_SEG    0x97FB
#define LEVEL_COUNT    0x3F60
#define LEVEL_ENTRY_BASE 0xA202 /* word per level, indexed by the count */
#define ENTRY_NEXT     0xA16C
#define ENTRY_LIMIT    0xA0E2
#define ENTRY_SIZE     0x19
#define ENTRY_HANDLE_LO 0x591
#define ENTRY_HANDLE_HI 0x593

/* BX = index * 0x19 (signed imul, DX = high half). */
static void index_times_entry(CPU *cpu, uint16_t index)
{
    cpu->ax = index;                         /* mov ax, si */
    cpu->dx = ENTRY_SIZE;                    /* mov dx, 0x19 */
    imul16(cpu, cpu->dx);                    /* imul dx */
    cpu->bx = cpu->ax;                       /* mov bx, ax */
}

void reload_view_level(CPU *cpu)
{
    cpu->cs = SEG_0D88;
    RECOMP_ENTER("fn_0DC9E");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = cpu->sp;                       /* mov bp, sp */
    cpu->sp = flags_sub16(cpu, cpu->sp, FRAME_LOCALS); /* sub sp, 0x4 */
    push16(cpu, cpu->si);                    /* push si */
    push16(cpu, cpu->di);                    /* push di */
    cpu->di = bp16(cpu, ARG_INDEX);          /* mov di, word ss:[bp+0xA] */
    stack_check(cpu, SEG_0D88);
    cpu->ax = mem_read16(cpu, cpu->ds, DG_FONT_SEG); /* mov ax, word ds:[0x97FB] */
    cpu->dx = mem_read16(cpu, cpu->ds, DG_FONT_OFF); /* mov dx, word ds:[0x97F9] */
    set_bp16(cpu, LOCAL_FONT_SEG, cpu->ax);   /* mov word ss:[bp+-0x2], ax */
    set_bp16(cpu, LOCAL_FONT_OFF, cpu->dx);   /* mov word ss:[bp+-0x4], dx */
    flags_cmp16(cpu, cpu->di, 0xFFFF);       /* cmp di, 0xFFFF */
    if (cc_e(cpu)) {
        cpu->ax = mem_read16(cpu, cpu->ds, ENTRY_NEXT); /* mov ax, word ds:[0xA16C] */
        mem_write16(cpu, cpu->ds, ENTRY_LIMIT, cpu->ax); /* mov word ds:[0xA0E2], ax */
    } else {
        cpu->bx = mem_read16(cpu, cpu->ds, LEVEL_COUNT); /* mov bx, word ds:[0x3F60] */
        cpu->bx = shl16(cpu, cpu->bx, 0x1);  /* shl bx, 0x1 */
        cpu->ax = mem_read16(cpu, cpu->ds, (uint16_t)(cpu->bx + LEVEL_ENTRY_BASE)); /* mov ax, word ds:[bx+-0x5DFE] */
        cpu->ax = flags_add16(cpu, cpu->ax, cpu->di); /* add ax, di */
        mem_write16(cpu, cpu->ds, ENTRY_LIMIT, cpu->ax); /* mov word ds:[0xA0E2], ax */
    }
    cpu->si = mem_read16(cpu, cpu->ds, ENTRY_NEXT); /* mov si, word ds:[0xA16C] */
    for (;;) {
        flags_cmp16(cpu, cpu->si, mem_read16(cpu, cpu->ds, ENTRY_LIMIT)); /* cmp si, word ds:[0xA0E2] */
        RECOMP_TICK(cpu);
        if (!cc_l(cpu))                      /* jl 0x0045 */
            break;
        index_times_entry(cpu, cpu->si);
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + ENTRY_HANDLE_HI), 0x0); /* mov word ds:[bx+0x593], 0x0 */
        mem_write16(cpu, cpu->ds, (uint16_t)(cpu->bx + ENTRY_HANDLE_LO), 0x0); /* mov word ds:[bx+0x591], 0x0 */
        cpu->si = inc16(cpu, cpu->si);       /* inc si */
    }
    push16(cpu, bp16(cpu, ARG_NAME_SEG));    /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, ARG_NAME_OFF));    /* push word ss:[bp+0x6] */
    push16(cpu, SEG_0D88);                   /* push cs */
    near_call(cpu, fn_0D885);                /* call 0xFBE7 load_view_level */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, LEVEL_COUNT, dec16(cpu, mem_read16(cpu, cpu->ds, LEVEL_COUNT))); /* dec word ds:[0x3F60] */
    cpu->ax = bp16(cpu, LOCAL_FONT_SEG);     /* mov ax, word ss:[bp+-0x2] */
    cpu->dx = bp16(cpu, LOCAL_FONT_OFF);     /* mov dx, word ss:[bp+-0x4] */
    mem_write16(cpu, cpu->ds, DG_FONT_SEG, cpu->ax); /* mov word ds:[0x97FB], ax */
    mem_write16(cpu, cpu->ds, DG_FONT_OFF, cpu->dx); /* mov word ds:[0x97F9], dx */
    cpu->di = pop16(cpu);                    /* pop di */
    cpu->si = pop16(cpu);                    /* pop si */
    cpu->sp = cpu->bp;                       /* mov sp, bp */
    cpu->bp = pop16(cpu);                    /* pop bp */
    far_return(cpu);                         /* retf */
}

/* 0x0DC9E: address shim for existing call sites. */
void fn_0DC9E(CPU *cpu) { reload_view_level(cpu); }

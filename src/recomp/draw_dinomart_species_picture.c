/*
 * draw_dinomart_species_picture.c - cleaned body of fn_247FA (linear 0x247FA).
 *
 * Far, entry 234B:134A. One word argument ss:[bp+6]: species. Frame of
 * 0xA bytes: record far pointer [bp-4], font record far pointer [bp-8],
 * y [bp-0xA]. SI (species) and DI (x) saved. Stack check.
 *
 * Called from setup_dinomart_screen for each species with byte
 * ds:0xBB24[si] == 0, and from animate_dinomart_scene at step 0xE.
 *
 *   record = find_object_by_id(0x64 + species)
 *   font record = DG_FONT + 0x190 (record 0x10)
 *   x = record.x + 8; y = record.y + 9
 *   draw_shape_clipped(0x10, 2, x, y, 0)
 *   mark_dirty_rect_both(x, y, font record width, font record height)
 *   update_hotspot(0x64 + species, -1, -1, 0)
 *
 * The routine after the retf is fn_24896 (its own entry); it cannot run
 * from here and stays only in the commented lift.
 *
 * Name inferred from behavior. fn_247FA is a one-line shim.
 *
 * src/recomp/fn_247FA_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_247FA(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_247FA");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0xA)); /* sub sp, 0xA */
//     push16(cpu, cpu->si);                    /* push si */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->si = (uint16_t)(mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* mov si, word ss:[bp+0x6] */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_247FA_000016;   /* ja 0x0016 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_247FA_000016:;
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x64)); /* add ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BACC(cpu);                           /* call 0B29:083C */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x2), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x2], dx */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x4], ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97FB)); /* mov ax, word ds:[0x97FB] */
//     cpu->dx = (uint16_t)(mem_read16(cpu, cpu->ds, 0x97F9)); /* mov dx, word ds:[0x97F9] */
//     cpu->dx = (uint16_t)(flags_add16(cpu, cpu->dx, 0x190)); /* add dx, 0x190 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x6), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0x6], ax */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8), (uint16_t)(cpu->dx)); /* mov word ss:[bp+-0x8], dx */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x4)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x4) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x4] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, cpu->bx)); /* mov ax, word es:[bx] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x8)); /* add ax, 0x8 */
//     cpu->di = (uint16_t)(cpu->ax);           /* mov di, ax */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov ax, word es:[bx+0x2] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x9)); /* add ax, 0x9 */
//     mem_write16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA), (uint16_t)(cpu->ax)); /* mov word ss:[bp+-0xA], ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, cpu->di);                    /* push di */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_10224(cpu);                           /* call 0F0B:1174 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     { uint16_t _o = mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0x8)); uint16_t _s = mem_read16(cpu, cpu->ss, (uint16_t)((uint16_t)(cpu->bp - 0x8) + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ss:[bp+-0x8] */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2))); /* mov al, byte es:[bx+0x2] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->es, cpu->bx)); /* push word es:[bx] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp - 0xA))); /* push word ss:[bp+-0xA] */
//     push16(cpu, cpu->di);                    /* push di */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C33E(cpu);                           /* call 0B29:10AE */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0xFFFF);            /* mov ax, 0xFFFF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(cpu->si);           /* mov ax, si */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 0x64)); /* add ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BA53(cpu);                           /* call 0B29:07C3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->di = (uint16_t)(pop16(cpu));        /* pop di */
//     cpu->si = (uint16_t)(pop16(cpu));        /* pop si */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_247FA_0000A7;   /* ja 0x00A7 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_247FA_0000A7:;
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x91D1); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x91D1 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x91D1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB22)); /* mov ax, word ds:[0xBB22] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6EF), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6EF], ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define ARG_SPECIES     0x6
#define LOC_Y           (-0xA)
#define LOC_FONT_OFF    (-0x8)
#define LOC_FONT_SEG    (-0x6)
#define LOC_REC_OFF     (-0x4)
#define LOC_REC_SEG     (-0x2)
#define DG_FONT_OFF     0x97F9
#define DG_FONT_SEG     0x97FB

/* Linear 0x247FA. */
void draw_dinomart_species_picture(CPU *cpu)
{
    uint16_t species;

    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_247FA");
    push16(cpu, cpu->bp);
    cpu->bp = cpu->sp;
    cpu->sp = flags_sub16(cpu, cpu->sp, 0xA);
    push16(cpu, cpu->si);
    push16(cpu, cpu->di);
    species = bp16(cpu, ARG_SPECIES);
    cpu->si = species;
    stack_check(cpu, SEG_234B);

    cpu->ax = flags_add16(cpu, cpu->si, 0x64);
    push16(cpu, cpu->ax);                            /* hotspot id 0x64 + species */
    far_call(cpu, SEG_234B, fn_0BACC);                /* find_object_by_id */
    pop_args(cpu, 0x2);
    set_bp16(cpu, LOC_REC_SEG, cpu->dx);
    set_bp16(cpu, LOC_REC_OFF, cpu->ax);
    cpu->ax = mem_read16(cpu, cpu->ds, DG_FONT_SEG);
    cpu->dx = mem_read16(cpu, cpu->ds, DG_FONT_OFF);
    cpu->dx = flags_add16(cpu, cpu->dx, 0x190);       /* font record 0x10 */
    set_bp16(cpu, LOC_FONT_SEG, cpu->ax);
    set_bp16(cpu, LOC_FONT_OFF, cpu->dx);

    cpu->bx = bp16(cpu, LOC_REC_OFF);                 /* les bx, record */
    cpu->es = bp16(cpu, LOC_REC_SEG);
    cpu->ax = flags_add16(cpu, mem_read16(cpu, cpu->es, cpu->bx), 0x8);
    cpu->di = cpu->ax;                               /* x = record.x + 8 */
    cpu->ax = flags_add16(cpu, mem_read16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2)), 0x9);
    set_bp16(cpu, LOC_Y, cpu->ax);                    /* y = record.y + 9 */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);                            /* 0 */
    push16(cpu, bp16(cpu, LOC_Y));
    push16(cpu, cpu->di);
    cpu->ax = 0x2;
    push16(cpu, cpu->ax);
    cpu->ax = 0x10;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_10224);                /* draw_shape_clipped */
    pop_args(cpu, 0xA);

    cpu->bx = bp16(cpu, LOC_FONT_OFF);                /* les bx, font record */
    cpu->es = bp16(cpu, LOC_FONT_SEG);
    cpu->al = mem_read8(cpu, cpu->es, (uint16_t)(cpu->bx + 0x2));
    cpu->ah = 0x0;
    push16(cpu, cpu->ax);                            /* height */
    push16(cpu, mem_read16(cpu, cpu->es, cpu->bx));   /* width */
    push16(cpu, bp16(cpu, LOC_Y));
    push16(cpu, cpu->di);
    far_call(cpu, SEG_234B, fn_0C33E);                /* mark_dirty_rect_both */
    pop_args(cpu, 0x8);

    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);                            /* 0 */
    cpu->ax = 0xFFFF;
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = flags_add16(cpu, cpu->si, 0x64);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_0BA53);                /* update_hotspot */
    pop_args(cpu, 0x8);

    cpu->di = pop16(cpu);
    cpu->si = pop16(cpu);
    cpu->sp = cpu->bp;
    cpu->bp = pop16(cpu);
    far_return(cpu);
}

/* 0x247FA: address shim for existing call sites. */
void fn_247FA(CPU *cpu) { draw_dinomart_species_picture(cpu); }

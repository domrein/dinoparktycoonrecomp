/*
 * position_dinocity_banner.c - cleaned body of fn_24896 (linear 0x24896).
 *
 * Far, entry 234B:13E6. No arguments, no frame. Stack check.
 * Called from setup_dinomart_screen, animate_dinomart_scene and
 * return_to_park_screen.
 *
 *   word [far ds:[0x91D1] + 0x6EF] = ds:[0xBB22] + DG_SCROLL
 *
 * The widescreen build's DINO_DYNAMIC_VGA hook (recompute ds:[0xBB22]
 * from SCREEN_W) is kept unchanged.
 *
 * The same bytes are also pasted after fn_247FA's retf.
 *
 * Name inferred from behavior. fn_24896 is a one-line shim.
 *
 * src/recomp/fn_24896_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#ifdef DINO_DYNAMIC_VGA
#include "video.h"
#endif
#include "screen.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_24896(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_24896");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_24896_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_24896_00000B:;
// #ifdef DINO_DYNAMIC_VGA
//     /* Recompute Dino City centered banner X so live window resizes keep it
//      * aligned with the shifted CURRENT CAPITAL text and blinking T. rex head. */
//     {
//         uint16_t _bx = mem_read16(cpu, cpu->ds, 0x97F9);
//         uint16_t _es = mem_read16(cpu, cpu->ds, 0x97FB);
//         if (_es || _bx) {
//             uint16_t _w = mem_read16(cpu, _es, (uint16_t)(_bx + 0x258));
//             mem_write16(cpu, cpu->ds, 0xBB22, (uint16_t)((uint16_t)(SCREEN_W - _w) >> 1));
//         }
//     }
// #endif
//     { uint16_t _o = mem_read16(cpu, cpu->ds, 0x91D1); uint16_t _s = mem_read16(cpu, cpu->ds, (uint16_t)(0x91D1 + 2)); cpu->bx = _o; cpu->es = _s; } /* les bx, word ds:[0x91D1] */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0xBB22)); /* mov ax, word ds:[0xBB22] */
//     cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, 0x3DEE))); /* add ax, word ds:[0x3DEE] */
//     mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6EF), (uint16_t)(cpu->ax)); /* mov word es:[bx+0x6EF], ax */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define OBJECT_TABLE    0x91D1
#define BANNER_X        0xBB22
#define DG_SCROLL       0x3DEE

/* Linear 0x24896. */
void position_dinocity_banner(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_24896");
    stack_check(cpu, SEG_234B);
#ifdef DINO_DYNAMIC_VGA
    /* Recompute Dino City centered banner X so live window resizes keep it
     * aligned with the shifted CURRENT CAPITAL text and blinking T. rex head. */
    {
        uint16_t _bx = mem_read16(cpu, cpu->ds, 0x97F9);
        uint16_t _es = mem_read16(cpu, cpu->ds, 0x97FB);
        if (_es || _bx) {
            uint16_t _w = mem_read16(cpu, _es, (uint16_t)(_bx + 0x258));
            mem_write16(cpu, cpu->ds, 0xBB22, (uint16_t)((uint16_t)(SCREEN_W - _w) >> 1));
        }
    }
#endif
    cpu->bx = mem_read16(cpu, cpu->ds, OBJECT_TABLE);            /* les bx, ds:[0x91D1] */
    cpu->es = mem_read16(cpu, cpu->ds, (uint16_t)(OBJECT_TABLE + 2));
    cpu->ax = mem_read16(cpu, cpu->ds, BANNER_X);
    cpu->ax = flags_add16(cpu, cpu->ax, mem_read16(cpu, cpu->ds, DG_SCROLL));
    mem_write16(cpu, cpu->es, (uint16_t)(cpu->bx + 0x6EF), cpu->ax);
    far_return(cpu);
}

/* 0x24896: address shim for existing call sites. */
void fn_24896(CPU *cpu) { position_dinocity_banner(cpu); }

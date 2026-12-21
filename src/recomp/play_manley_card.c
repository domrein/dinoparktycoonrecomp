/*
 * play_manley_card.c - cleaned body of fn_180AF (linear 0x180AF).
 *
 * Far, entry 13C5:445F; reached by a near call that pushes CS and 0xFFFF.
 * No arguments, no frame (no push bp). Stack check. Plays the Manley
 * card; called from the intro card sequence fn_18186 after the MECC card
 * (play_mecc_card, fn_17E58).
 *
 *   if intro_title_armed(): (DINO_DYNAMIC_VGA: intro_card_wide_end) return
 *   fn_0F033(ds:0x568B "credits.pic", 0, 0); fn_0D885(ds:0x56AD
 *     "manley.act"); ds:[0xBA98] = fn_08DB7(ds:0x56B8 "clapper.abt")
 *   fn_0C1F6(); present page 3; fn_0C1F6(); fn_1A39A(); fn_19962(3, 1);
 *   fade_in_palette (fn_0F6A4)
 *   while fn_07BA2() != 0: a click ends the card
 *   loop:
 *     fn_0C1F6(); if fn_19D34(3) != 0: fn_1A39A()
 *     present page 3
 *     if ds:[0xA8C8] != 0: fn_08AB8(sound); ds:[0xA8C8] = 0
 *     if fn_07BA2() != 0 (or a click): stop
 *     if ds:[0xA8CA] != 0: stop
 *   fn_0E659(ds:[0x3F60] - 1); fn_08F75()
 *
 * The intro click hooks and the DINO_DYNAMIC_VGA widescreen hooks
 * (intro_card_wide_begin / intro_card_fill_right with colour 0x00) are
 * kept unchanged from the lifted body.
 *
 * The name play_manley_card is inferred from behavior. fn_180AF is a
 * one-line shim.
 *
 * src/recomp/fn_180AF_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"
#ifdef DINO_DYNAMIC_VGA
#include "video.h"
void intro_card_wide_begin(CPU *cpu, uint8_t colour);
void intro_card_fill_right(CPU *cpu, uint8_t colour);
void intro_card_wide_end(CPU *cpu);
#endif

#define SOUND_HANDLE   0xBA98
#define SOUND_SEG      0xBA9A
#define SOUND_PENDING  0xA8C8
#define CARD_DONE      0xA8CA
#define LEVEL          0x3F60


// Old lifted code (src/recomp/gen/recomp_009.c), kept for review:
//
// void fn_180AF(CPU *cpu)
// {
//     cpu->cs = SEG_13C5;
//     RECOMP_ENTER("fn_180AF");
//     /* A click on the MECC card armed this. Skip the Manley card and let the
//      * caller bring up the title. */
//     { extern int intro_title_armed(void);
//       if (intro_title_armed()) {
// #ifdef DINO_DYNAMIC_VGA
//           intro_card_wide_end(cpu);
// #endif
//           { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; }
//       }
//     }
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_180AF_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_180AF_00000B:;
// #ifdef DINO_DYNAMIC_VGA
//     intro_card_wide_begin(cpu, 0x00);
// #endif
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x568B);            /* mov ax, 0x568B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x56AD);            /* mov ax, 0x56AD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x56B8);            /* mov ax, 0x56B8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08DB7(cpu);                           /* call 0862:0797 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xBA9A, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
//     mem_write16(cpu, cpu->ds, 0xBA98, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1F6(cpu);                           /* call 0B29:0F66 */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
// #ifdef DINO_DYNAMIC_VGA
//     intro_card_fill_right(cpu, 0x00);
// #endif
//     fn_1005A(cpu);                           /* call 0F0B:0FAA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1F6(cpu);                           /* call 0B29:0F66 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A39A(cpu);                           /* call 1984:0B5A */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19962(cpu);                           /* call 1984:0122 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F6A4(cpu);                           /* call 0F0B:05F4 */
// L_fn_180AF_00006A:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07BA2(cpu);                           /* call 07AC:00E2 */
//     { extern int intro_card_click(void);
//       if (intro_card_click()) goto L_fn_180AF_0000C4; }
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     RECOMP_TICK(cpu);
//     if (cc_ne(cpu)) goto L_fn_180AF_00006A;  /* jne 0x006A */
// L_fn_180AF_000073:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C1F6(cpu);                           /* call 0B29:0F66 */
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_19D34(cpu);                           /* call 1984:04F4 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_e(cpu)) goto L_fn_180AF_00008C;   /* je 0x008C */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1A39A(cpu);                           /* call 1984:0B5A */
// L_fn_180AF_00008C:;
//     cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
// #ifdef DINO_DYNAMIC_VGA
//     intro_card_fill_right(cpu, 0x00);
// #endif
//     fn_1005A(cpu);                           /* call 0F0B:0FAA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8C8), 0x0); /* cmp word ds:[0xA8C8], 0x0 */
//     if (cc_e(cpu)) goto L_fn_180AF_0000B4;   /* je 0x00B4 */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA9A)); /* push word ds:[0xBA9A] */
//     push16(cpu, mem_read16(cpu, cpu->ds, 0xBA98)); /* push word ds:[0xBA98] */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08AB8(cpu);                           /* call 0862:0498 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     mem_write16(cpu, cpu->ds, 0xA8C8, (uint16_t)(0x0)); /* mov word ds:[0xA8C8], 0x0 */
// L_fn_180AF_0000B4:;
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_07BA2(cpu);                           /* call 07AC:00E2 */
//     { extern int intro_card_click(void);
//       if (intro_card_click()) cpu->ax = (uint16_t)(0x1); }
//     { uint16_t _r = cpu->ax | cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* or ax, ax */
//     if (cc_ne(cpu)) goto L_fn_180AF_0000C4;  /* jne 0x00C4 */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0xA8CA), 0x0); /* cmp word ds:[0xA8CA], 0x0 */
//     RECOMP_TICK(cpu);
//     if (cc_e(cpu)) goto L_fn_180AF_000073;   /* je 0x0073 */
// L_fn_180AF_0000C4:;
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_13C5); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }
//
void play_manley_card(CPU *cpu)
{
    int done = 0;
    cpu->cs = SEG_13C5;
    RECOMP_ENTER("fn_180AF");
    /* A click on the MECC card armed this. Skip the Manley card and let the
     * caller bring up the title. */
    { extern int intro_title_armed(void);
      if (intro_title_armed()) {
#ifdef DINO_DYNAMIC_VGA
          intro_card_wide_end(cpu);
#endif
          { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; }
      }
    }
    stack_check(cpu, SEG_13C5);
#ifdef DINO_DYNAMIC_VGA
    intro_card_wide_begin(cpu, 0x00);
#endif

    /* Load credits.pic index 0, MANLEY.ACT and the clapper sound */
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax); /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x568B);            /* mov ax, 0x568B */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_0F033);       /* call 0D88:17B3 */
    pop_args(cpu, 0x8);                      /* add sp, 0x8 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x56AD);            /* mov ax, 0x56AD */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_0D885);       /* call 0D88:0005 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = (uint16_t)(0x56B8);            /* mov ax, 0x56B8 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_08DB7);       /* call 0862:0797 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    mem_write16(cpu, cpu->ds, SOUND_SEG, (uint16_t)(cpu->dx)); /* mov word ds:[0xBA9A], dx */
    mem_write16(cpu, cpu->ds, SOUND_HANDLE, (uint16_t)(cpu->ax)); /* mov word ds:[0xBA98], ax */
    far_call(cpu, SEG_13C5, fn_0C1F6);       /* call 0B29:0F66 */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
#ifdef DINO_DYNAMIC_VGA
    intro_card_fill_right(cpu, 0x00);
#endif
    far_call(cpu, SEG_13C5, fn_1005A);       /* call 0F0B:0FAA */
    pop_args(cpu, 0x2);                      /* add sp, 0x2 */
    far_call(cpu, SEG_13C5, fn_0C1F6);       /* call 0B29:0F66 */
    far_call(cpu, SEG_13C5, fn_1A39A);       /* call 1984:0B5A */
    cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    cpu->al = (uint8_t)(0x3);                /* mov al, 0x3 */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_19962);       /* call 1984:0122 */
    pop_args(cpu, 0x4);                      /* add sp, 0x4 */
    far_call(cpu, SEG_13C5, fn_0F6A4);       /* call 0F0B:05F4 */

    /* Wait while fn_07BA2() is nonzero; a click ends the card */
    for (;;) {
        far_call(cpu, SEG_13C5, fn_07BA2);   /* call 07AC:00E2 */
        { extern int intro_card_click(void);
          if (intro_card_click()) { done = 1; break; } }
        cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
        RECOMP_TICK(cpu);
        if (!cc_ne(cpu)) break;              /* jne 0x006A */
    }

    /* Play until a key / click, or until ds:[0xA8CA] is set */
    while (!done) {
        far_call(cpu, SEG_13C5, fn_0C1F6);   /* call 0B29:0F66 */
        cpu->al = (uint8_t)(0x3);            /* mov al, 0x3 */
        push16(cpu, cpu->ax);                /* push ax */
        far_call(cpu, SEG_13C5, fn_19D34);   /* call 1984:04F4 */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
        cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
        if (!cc_e(cpu))                      /* je 0x008C */
            far_call(cpu, SEG_13C5, fn_1A39A); /* call 1984:0B5A */
        cpu->al = (uint8_t)(0x3);            /* mov al, 0x3 */
        push16(cpu, cpu->ax);                /* push ax */
#ifdef DINO_DYNAMIC_VGA
        intro_card_fill_right(cpu, 0x00);
#endif
        far_call(cpu, SEG_13C5, fn_1005A);   /* call 0F0B:0FAA */
        pop_args(cpu, 0x2);                  /* add sp, 0x2 */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, SOUND_PENDING), 0x0); /* cmp word ds:[0xA8C8], 0x0 */
        if (!cc_e(cpu)) {                    /* je 0x00B4 */
            push16(cpu, mem_read16(cpu, cpu->ds, SOUND_SEG)); /* push word ds:[0xBA9A] */
            push16(cpu, mem_read16(cpu, cpu->ds, SOUND_HANDLE)); /* push word ds:[0xBA98] */
            far_call(cpu, SEG_13C5, fn_08AB8); /* call 0862:0498 */
            pop_args(cpu, 0x4);              /* add sp, 0x4 */
            mem_write16(cpu, cpu->ds, SOUND_PENDING, (uint16_t)(0x0)); /* mov word ds:[0xA8C8], 0x0 */
        }
        far_call(cpu, SEG_13C5, fn_07BA2);   /* call 07AC:00E2 */
        { extern int intro_card_click(void);
          if (intro_card_click()) cpu->ax = (uint16_t)(0x1); }
        cpu->ax = logic16(cpu, cpu->ax | cpu->ax); /* or ax, ax */
        if (cc_ne(cpu)) break;               /* jne 0x00C4 */
        flags_cmp16(cpu, mem_read16(cpu, cpu->ds, CARD_DONE), 0x0); /* cmp word ds:[0xA8CA], 0x0 */
        RECOMP_TICK(cpu);
        if (!cc_e(cpu)) break;               /* je 0x0073 */
    }

    cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, LEVEL)); /* mov ax, word ds:[0x3F60] */
    cpu->ax = dec16(cpu, cpu->ax);           /* dec ax */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_13C5, fn_0E659);       /* call 0D88:0DD9 */
    pop_args(cpu, 0x2);                      /* add sp, 0x2 */
    far_call(cpu, SEG_13C5, fn_08F75);       /* call 0862:0955 */
    far_return(cpu);                         /* retf */
}

void fn_180AF(CPU *cpu) { play_manley_card(cpu); }

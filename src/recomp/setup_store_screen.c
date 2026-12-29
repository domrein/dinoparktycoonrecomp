/*
 * setup_store_screen.c - cleaned body of fn_24532 (linear 0x24532).
 *
 * Far, entry 234B:1082. No arguments, no frame. Stack check.
 *
 * State 7 of run_game_state_machine (also called from check_save_path).
 * Sets up the store screen:
 *   ds:[0x3C62] = 1; ds:[0x685E] = 0
 *   save_period_snapshot(); fn_08F75(); load_view_level("store.act")
 *   fn_071EF(1, 0) (byte pushes, AH kept)
 *   clear_dirty_map(byte ds:[0x4292]); clear_dirty_map(ds:[0x4292] == 0)
 *   reset_object_tables()
 *   handlers ds:[0x97DF..0x97F5]: 13C5:4112, 234B:0EFE (blink_store_selection),
 *     1B5D:0CD6, 234B:0655 (store_screen_handler), 234B:05FE
 *     (enter_store_screen), 234B:0064 (store_help_key_handler)
 *   load_picture_slot("blueprnt.pic", 0, 1); load_picture_slot("store.pic", 0, 0)
 *   DG_SCROLL = 0; run_view_event_loop(7, ds:[0x3F60] - 1);
 *   release_view_levels(ds:[0x3F60] - 1)
 *
 * Name inferred from behavior. fn_24532 is a one-line shim.
 *
 * src/recomp/fn_24532_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "clean_ops.h"

/* Lifted body from src/recomp/gen/recomp_012.c (verbatim): */
// void fn_24532(CPU *cpu)
// {
//     cpu->cs = SEG_234B;
//     RECOMP_ENTER("fn_24532");
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_24532_00000B;   /* ja 0x000B */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_24532_00000B:;
//     mem_write16(cpu, cpu->ds, 0x3C62, (uint16_t)(0x1)); /* mov word ds:[0x3C62], 0x1 */
//     mem_write16(cpu, cpu->ds, 0x685E, (uint16_t)(0x0)); /* mov word ds:[0x685E], 0x0 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_1D0A0(cpu);                           /* call 1D0A:0000 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_08F75(cpu);                           /* call 0862:0955 */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x68E8);            /* mov ax, 0x68E8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0D885(cpu);                           /* call 0D88:0005 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(0x0);                /* mov al, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->al = (uint8_t)(0x1);                /* mov al, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_071EF(cpu);                           /* call 0693:08BF */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     cpu->al = (uint8_t)(mem_read8(cpu, cpu->ds, 0x4292)); /* mov al, byte ds:[0x4292] */
//     cpu->ah = (uint8_t)(0x0);                /* mov ah, 0x0 */
//     cpu->ax = (uint16_t)(flags_sub16(cpu, 0, cpu->ax)); /* neg ax */
//     cpu->ax = (uint16_t)(flags_sbb(cpu, cpu->ax, cpu->ax, 16)); /* sbb ax, ax */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_add16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* inc ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0C2C3(cpu);                           /* call 0B29:1033 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0BB0B(cpu);                           /* call 0B29:087B */
//     mem_write16(cpu, cpu->ds, 0x97E5, (uint16_t)(0x234B)); /* mov word ds:[0x97E5], 0x234B */
//     mem_write16(cpu, cpu->ds, 0x97E3, (uint16_t)(0xEFE)); /* mov word ds:[0x97E3], 0xEFE */
//     mem_write16(cpu, cpu->ds, 0x97E1, (uint16_t)(0x13C5)); /* mov word ds:[0x97E1], 0x13C5 */
//     mem_write16(cpu, cpu->ds, 0x97DF, (uint16_t)(0x4112)); /* mov word ds:[0x97DF], 0x4112 */
//     mem_write16(cpu, cpu->ds, 0x97E9, (uint16_t)(0x1B5D)); /* mov word ds:[0x97E9], 0x1B5D */
//     mem_write16(cpu, cpu->ds, 0x97E7, (uint16_t)(0xCD6)); /* mov word ds:[0x97E7], 0xCD6 */
//     mem_write16(cpu, cpu->ds, 0x97ED, (uint16_t)(0x234B)); /* mov word ds:[0x97ED], 0x234B */
//     mem_write16(cpu, cpu->ds, 0x97EB, (uint16_t)(0x655)); /* mov word ds:[0x97EB], 0x655 */
//     mem_write16(cpu, cpu->ds, 0x97F1, (uint16_t)(0x234B)); /* mov word ds:[0x97F1], 0x234B */
//     mem_write16(cpu, cpu->ds, 0x97EF, (uint16_t)(0x5FE)); /* mov word ds:[0x97EF], 0x5FE */
//     mem_write16(cpu, cpu->ds, 0x97F5, (uint16_t)(0x234B)); /* mov word ds:[0x97F5], 0x234B */
//     mem_write16(cpu, cpu->ds, 0x97F3, (uint16_t)(0x64)); /* mov word ds:[0x97F3], 0x64 */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x68F2);            /* mov ax, 0x68F2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x68DE);            /* mov ax, 0x68DE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0F033(cpu);                           /* call 0D88:17B3 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     mem_write16(cpu, cpu->ds, 0x3DEE, (uint16_t)(0x0)); /* mov word ds:[0x3DEE], 0x0 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     cpu->ax = (uint16_t)(0x7);               /* mov ax, 0x7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0B73A(cpu);                           /* call 0B29:04AA */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x4)); /* add sp, 0x4 */
//     cpu->ax = (uint16_t)(mem_read16(cpu, cpu->ds, 0x3F60)); /* mov ax, word ds:[0x3F60] */
//     { int _cf = cf(cpu); cpu->ax = (uint16_t)(flags_sub16(cpu, cpu->ax, 1)); if (_cf) cpu->flags |= FLAG_CF; else cpu->flags &= ~FLAG_CF; } /* dec ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_234B); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_0E659(cpu);                           /* call 0D88:0DD9 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x2)); /* add sp, 0x2 */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

#define SCREEN_STATE    0x3C62
#define STORE_BUSY      0x685E
#define DIRTY_SELECT    0x4292
#define DG_SCROLL       0x3DEE
#define VIEW_LEVEL      0x3F60
#define STORE_ACT       0x68E8
#define BLUEPRNT_PIC    0x68F2
#define STORE_PIC       0x68DE

/* ds:0x97DF..0x97F6: screen handler far pointers (offset, segment). */
static void set_store_handlers(CPU *cpu)
{
    mem_write16(cpu, cpu->ds, 0x97E5, 0x234B);
    mem_write16(cpu, cpu->ds, 0x97E3, 0xEFE);    /* 234B:0EFE blink_store_selection */
    mem_write16(cpu, cpu->ds, 0x97E1, 0x13C5);
    mem_write16(cpu, cpu->ds, 0x97DF, 0x4112);   /* 13C5:4112 */
    mem_write16(cpu, cpu->ds, 0x97E9, 0x1B5D);
    mem_write16(cpu, cpu->ds, 0x97E7, 0xCD6);    /* 1B5D:0CD6 park_frame */
    mem_write16(cpu, cpu->ds, 0x97ED, 0x234B);
    mem_write16(cpu, cpu->ds, 0x97EB, 0x655);    /* 234B:0655 store_screen_handler */
    mem_write16(cpu, cpu->ds, 0x97F1, 0x234B);
    mem_write16(cpu, cpu->ds, 0x97EF, 0x5FE);    /* 234B:05FE enter_store_screen */
    mem_write16(cpu, cpu->ds, 0x97F5, 0x234B);
    mem_write16(cpu, cpu->ds, 0x97F3, 0x64);     /* 234B:0064 store_help_key_handler */
}

/* Linear 0x24532. */
void setup_store_screen(CPU *cpu)
{
    cpu->cs = SEG_234B;
    RECOMP_ENTER("fn_24532");
    stack_check(cpu, SEG_234B);

    mem_write16(cpu, cpu->ds, SCREEN_STATE, 0x1);
    mem_write16(cpu, cpu->ds, STORE_BUSY, 0x0);
    far_call(cpu, SEG_234B, fn_1D0A0);                /* save_period_snapshot */
    far_call(cpu, SEG_234B, fn_08F75);
    push16(cpu, cpu->ds);
    cpu->ax = STORE_ACT;
    push16(cpu, cpu->ax);                            /* "store.act" */
    far_call(cpu, SEG_234B, fn_0D885);                /* load_view_level */
    pop_args(cpu, 0x4);
    cpu->al = 0x0;
    push16(cpu, cpu->ax);                            /* 0 (AH kept) */
    cpu->al = 0x1;
    push16(cpu, cpu->ax);                            /* 1 (AH kept) */
    far_call(cpu, SEG_234B, fn_071EF);
    pop_args(cpu, 0x4);
    cpu->al = mem_read8(cpu, cpu->ds, DIRTY_SELECT);
    cpu->ah = 0x0;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_0C2C3);                /* clear_dirty_map */
    pop_args(cpu, 0x2);
    cpu->al = mem_read8(cpu, cpu->ds, DIRTY_SELECT);
    cpu->ah = 0x0;
    cpu->ax = flags_sub16(cpu, 0, cpu->ax);           /* neg ax */
    cpu->ax = flags_sbb(cpu, cpu->ax, cpu->ax, 16);   /* sbb ax, ax */
    cpu->ax = inc16(cpu, cpu->ax);                    /* == 0 ? 1 : 0 */
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_0C2C3);
    pop_args(cpu, 0x2);
    far_call(cpu, SEG_234B, fn_0BB0B);                /* reset_object_tables */
    set_store_handlers(cpu);
    cpu->ax = 0x1;
    push16(cpu, cpu->ax);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = BLUEPRNT_PIC;
    push16(cpu, cpu->ax);                            /* "blueprnt.pic" */
    far_call(cpu, SEG_234B, fn_0F033);                /* load_picture_slot */
    pop_args(cpu, 0x8);
    cpu->ax = logic16(cpu, cpu->ax ^ cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    push16(cpu, cpu->ds);
    cpu->ax = STORE_PIC;
    push16(cpu, cpu->ax);                            /* "store.pic" */
    far_call(cpu, SEG_234B, fn_0F033);
    pop_args(cpu, 0x8);
    mem_write16(cpu, cpu->ds, DG_SCROLL, 0x0);
    cpu->ax = mem_read16(cpu, cpu->ds, VIEW_LEVEL);
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    cpu->ax = 0x7;
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_0B73A);                /* run_view_event_loop */
    pop_args(cpu, 0x4);
    cpu->ax = mem_read16(cpu, cpu->ds, VIEW_LEVEL);
    cpu->ax = dec16(cpu, cpu->ax);
    push16(cpu, cpu->ax);
    far_call(cpu, SEG_234B, fn_0E659);                /* release_view_levels */
    pop_args(cpu, 0x2);
    far_return(cpu);
}

/* 0x24532: address shim for existing call sites. */
void fn_24532(CPU *cpu) { setup_store_screen(cpu); }

/*
 * write_save_game.c - cleaned body of fn_29FEE (linear 0x29FEE).
 *
 * Far, entry 28FF:0FFE. Arguments:
 *   ss:[bp+0x6]:[bp+0x8]  far pointer to the open save file (FILE *)
 *   ss:[bp+0xA]:[bp+0xC]  far pointer to the save name / description
 *
 *   memset(ss:[bp-0x8A], 0, 0x64)        zero the 100-byte scratch block
 *   strcpy(ss:[bp-0x26], name)           copy the save name
 *   fwrite(ss:[bp-0x26], 0x1F, file)     31-byte name field
 *   memcpy(ss:[bp-0x6], ds:0x706C, 5)    version string "V1.1 "
 *   fwrite(ss:[bp-0x6], 5, file)
 *   then a fixed sequence of fwrite(ds:<global>, size, file) calls that
 *   dump the game state: date (month, year, quarter, period day), escape
 *   and quarter flags, the monthly history arrays (0xF0 / 0x78 / ... byte
 *   blocks), cash, pens ds:0x4384 and the saved pen table ds:0xB91C
 *   (0xC8 bytes each), staff, food, loans, events, visitors, ...
 *   fwrite(ss:[bp-0x8A], 0x64, file)     the zeroed 100-byte block last
 *   returns 1
 *
 * The caller (fn_2A6EC) builds "dinosg.%03d" and opens it for writing,
 * hence the name write_save_game. The body is straight-line code; the
 * 0xC8 sizes are 200-byte copy sizes, not screen heights, so they stay
 * literal. There are no widescreen hooks.
 *
 * The name write_save_game is inferred from behavior. fn_29FEE is a
 * one-line shim.
 *
 * src/recomp/fn_29FEE_test.c runs a verbatim lifted copy beside this body.
 */
#include "gen/recomp_all.h"
#include "screen.h"
#include "dgroup.h"
#include "clean_ops.h"

#define ARG_FILE_OFF   0x6   /* far pointer to the open save file: offset */
#define ARG_FILE_SEG   0x8   /* ... segment */
#define SAVE_VERSION       0x706C
#define SAVE_6FB2          0x6FB2
#define MONTH              0xCCFE
#define YEAR               0xCCFC
#define QUARTER            0xCCFA
#define PERIOD_DAY         0xBF61
#define ESCAPED            0x6FB0
#define QUARTER_PENDING    0xBFDD
#define YEAR_END_FLAG      0xBFDB
#define FEES_DISABLED      0x6FCB
#define MONTHLY_CBF3       0xCBF3
#define MONTHLY_CB03       0xCB03
#define ARRAY_BFE3         0xBFE3
#define ARRAY_C00B         0xC00B
#define ARRAY_CA13         0xCA13
#define ARRAY_C99B         0xC99B
#define ARRAY_CA8B         0xCA8B
#define MONTHLY_C8AB       0xC8AB
#define MONTHLY_C7BB       0xC7BB
#define MONTHLY_C6CB       0xC6CB
#define MONTHLY_C5DB       0xC5DB
#define LEDGER_C3FB        0xC3FB
#define MONTHLY_C30B       0xC30B
#define MONTHLY_C21B       0xC21B
#define MONTHLY_C12B       0xC12B
#define MONTHLY_C03B       0xC03B
#define LEDGER             0xC4EB
#define ARRAY_BFCB         0xBFCB
#define ARRAY_BB24         0xBB24
#define SAVE_6FB8          0x6FB8
#define WORK_LO            0xBAD4
#define CASH_LO            0x5C3A
#define SAVE_6FBC          0x6FBC
#define PENS               0x4384
#define SAVED_PEN_TABLE    0xB91C
#define LAND_TYPE          0x6FAE
#define SAVE_BA96          0xBA96
#define STATE_COPY         0x3C5E
#define PREV_STATE         0x3C5A
#define HUNGER_LO          0x6FC0
#define FOOD_STORE         0x6F94
#define BUILDING_COUNTS    0x6FA6
#define STAFF_COUNT        0x6F88
#define REPORT_PENDING     0x6FB6
#define SAVE_6FC4          0x6FC4
#define ADS_BOUGHT         0x689D
#define LOAN_LO            0xBFBB
#define REPORT_FLAGS       0xBFBA
#define FEED_BOOST         0xBFB9
#define DAILY_EVENTS_DONE  0xBF5C
#define EVENTS_DONE        0xBF5A
#define SAVE_BFB7          0xBFB7
#define ARRAY_BFA3         0xBFA3
#define SAVE_BFA1          0xBFA1
#define SAVE_3D17          0x3D17
#define SAVE_3C60          0x3C60
#define EVENT_TIMER        0xBF9D
#define EVENT_FLAG         0xBF9B
#define HIRE_TYPE          0xBF99
#define HIRE_PENDING       0xBF97
#define VISITORS_LO        0xBFDF
#define ARRAY_BF65         0xBF65
#define SAVE_6FDC          0x6FDC
#define SAVE_6FC9          0x6FC9
#define SELECTION          0x6BFE
#define SELECTION_MODE     0xBF24
#define ARRAY_BEFC         0xBEFC
#define ADS_ACTIVE         0xBF4E
#define SAVE_5852          0x5852
#define SAVE_5854          0x5854
#define SAVE_5858          0x5858
#define SAVE_585A          0x585A
#define PEN_COUNT          0x444C
#define PERIODS            0xBF63

// Old lifted code, kept for review:
//
// void fn_29FEE(CPU *cpu)
// {
//     cpu->cs = SEG_28FF;
//     RECOMP_ENTER("fn_29FEE");
//     push16(cpu, cpu->bp);                    /* push bp */
//     cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
//     cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8A)); /* sub sp, 0x8A */
//     flags_cmp16(cpu, mem_read16(cpu, cpu->ds, 0x3DE4), cpu->sp); /* cmp word ds:[0x3DE4], sp */
//     if (cc_a(cpu)) goto L_fn_29FEE_000012;   /* ja 0x0012 */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_031FF(cpu);                           /* call 0000:31FF */
// L_fn_29FEE_000012:;
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8A)); /* lea ax, word ss:[bp+-0x8A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05000(cpu);                           /* call 0000:5000 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xC))); /* push word ss:[bp+0xC] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0xA))); /* push word ss:[bp+0xA] */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05E79(cpu);                           /* call 0000:5E79 */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0x8)); /* add sp, 0x8 */
//     cpu->ax = (uint16_t)(0x1F);              /* mov ax, 0x1F */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x706C);            /* mov ax, 0x706C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_05F9D(cpu);                           /* call 0000:5F9D */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FB2);            /* mov ax, 0x6FB2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCCFE);            /* mov ax, 0xCCFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCCFC);            /* mov ax, 0xCCFC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCCFA);            /* mov ax, 0xCCFA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF61);            /* mov ax, 0xBF61 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FB0);            /* mov ax, 0x6FB0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFDD);            /* mov ax, 0xBFDD */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFDB);            /* mov ax, 0xBFDB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FCB);            /* mov ax, 0x6FCB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCBF3);            /* mov ax, 0xCBF3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCB03);            /* mov ax, 0xCB03 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFE3);            /* mov ax, 0xBFE3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC00B);            /* mov ax, 0xC00B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCA13);            /* mov ax, 0xCA13 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC99B);            /* mov ax, 0xC99B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xCA8B);            /* mov ax, 0xCA8B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC8AB);            /* mov ax, 0xC8AB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC7BB);            /* mov ax, 0xC7BB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC6CB);            /* mov ax, 0xC6CB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC5DB);            /* mov ax, 0xC5DB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC3FB);            /* mov ax, 0xC3FB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC30B);            /* mov ax, 0xC30B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC21B);            /* mov ax, 0xC21B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC12B);            /* mov ax, 0xC12B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC03B);            /* mov ax, 0xC03B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xC4EB);            /* mov ax, 0xC4EB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFCB);            /* mov ax, 0xBFCB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBB24);            /* mov ax, 0xBB24 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FB8);            /* mov ax, 0x6FB8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBAD4);            /* mov ax, 0xBAD4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5C3A);            /* mov ax, 0x5C3A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FBC);            /* mov ax, 0x6FBC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x4384);            /* mov ax, 0x4384 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xB91C);            /* mov ax, 0xB91C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FAE);            /* mov ax, 0x6FAE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBA96);            /* mov ax, 0xBA96 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3C5E);            /* mov ax, 0x3C5E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3C5A);            /* mov ax, 0x3C5A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FC0);            /* mov ax, 0x6FC0 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F94);            /* mov ax, 0x6F94 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FA6);            /* mov ax, 0x6FA6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6F88);            /* mov ax, 0x6F88 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FB6);            /* mov ax, 0x6FB6 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FC4);            /* mov ax, 0x6FC4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x689D);            /* mov ax, 0x689D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFBB);            /* mov ax, 0xBFBB */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFBA);            /* mov ax, 0xBFBA */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFB9);            /* mov ax, 0xBFB9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF5C);            /* mov ax, 0xBF5C */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF5A);            /* mov ax, 0xBF5A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFB7);            /* mov ax, 0xBFB7 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFA3);            /* mov ax, 0xBFA3 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFA1);            /* mov ax, 0xBFA1 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3D17);            /* mov ax, 0x3D17 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x3C60);            /* mov ax, 0x3C60 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF9D);            /* mov ax, 0xBF9D */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF9B);            /* mov ax, 0xBF9B */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF99);            /* mov ax, 0xBF99 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF97);            /* mov ax, 0xBF97 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBFDF);            /* mov ax, 0xBFDF */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF65);            /* mov ax, 0xBF65 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FDC);            /* mov ax, 0x6FDC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6FC9);            /* mov ax, 0x6FC9 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x6BFE);            /* mov ax, 0x6BFE */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF24);            /* mov ax, 0xBF24 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBEFC);            /* mov ax, 0xBEFC */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0xBF4E);            /* mov ax, 0xBF4E */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5852);            /* mov ax, 0x5852 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5854);            /* mov ax, 0x5854 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x5858);            /* mov ax, 0x5858 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ds);                    /* push ds */
//     cpu->ax = (uint16_t)(0x585A);            /* mov ax, 0x585A */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, cpu->ss);                    /* push ss */
//     cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8A)); /* lea ax, word ss:[bp+-0x8A] */
//     push16(cpu, cpu->ax);                    /* push ax */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x8))); /* push word ss:[bp+0x8] */
//     push16(cpu, mem_read16(cpu, cpu->ss, (uint16_t)(cpu->bp + 0x6))); /* push word ss:[bp+0x6] */
//     push16(cpu, SEG_28FF); push16(cpu, 0xFFFF); /* far call return addr */
//     fn_197AD(cpu);                           /* call 195E:01CD */
//     cpu->sp = (uint16_t)(flags_add16(cpu, cpu->sp, 0xA)); /* add sp, 0xA */
//     cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
//     cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
//     cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
//     { uint16_t _ip=pop16(cpu); uint16_t _cs=pop16(cpu); if (_ip != 0xFFFF && _ip != 0) recomp_dispatch(cpu,_cs,_ip); return; } /* retf */
// }

void write_save_game(CPU *cpu)
{
    cpu->cs = SEG_28FF;
    RECOMP_ENTER("fn_29FEE");
    push16(cpu, cpu->bp);                    /* push bp */
    cpu->bp = (uint16_t)(cpu->sp);           /* mov bp, sp */
    cpu->sp = (uint16_t)(flags_sub16(cpu, cpu->sp, 0x8A)); /* sub sp, 0x8A */
    stack_check(cpu, SEG_28FF);
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    { uint16_t _r = cpu->ax ^ cpu->ax; flags_logic16(cpu, _r); cpu->ax = (uint16_t)(_r); } /* xor ax, ax */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8A)); /* lea ax, word ss:[bp+-0x8A] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_05000); /* call 0000:5000 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    push16(cpu, bp16(cpu, 0xC)); /* push word ss:[bp+0xC] */
    push16(cpu, bp16(cpu, 0xA)); /* push word ss:[bp+0xA] */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_05E79); /* call 0000:5E79 */
    pop_args(cpu, 0x8); /* add sp, 0x8 */
    cpu->ax = (uint16_t)(0x1F);              /* mov ax, 0x1F */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x26)); /* lea ax, word ss:[bp+-0x26] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_VERSION;            /* mov ax, 0x706C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    far_call(cpu, SEG_28FF, fn_05F9D); /* call 0000:5F9D */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x5);               /* mov ax, 0x5 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x6)); /* lea ax, word ss:[bp+-0x6] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_6FB2;            /* mov ax, 0x6FB2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = MONTH;            /* mov ax, 0xCCFE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = YEAR;            /* mov ax, 0xCCFC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = QUARTER;            /* mov ax, 0xCCFA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = PERIOD_DAY;            /* mov ax, 0xBF61 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ESCAPED;            /* mov ax, 0x6FB0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = QUARTER_PENDING;            /* mov ax, 0xBFDD */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = YEAR_END_FLAG;            /* mov ax, 0xBFDB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = FEES_DISABLED;            /* mov ax, 0x6FCB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = MONTHLY_CBF3;            /* mov ax, 0xCBF3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = MONTHLY_CB03;            /* mov ax, 0xCB03 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x28);              /* mov ax, 0x28 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ARRAY_BFE3;            /* mov ax, 0xBFE3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x30);              /* mov ax, 0x30 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ARRAY_C00B;            /* mov ax, 0xC00B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ARRAY_CA13;            /* mov ax, 0xCA13 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ARRAY_C99B;            /* mov ax, 0xC99B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x78);              /* mov ax, 0x78 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ARRAY_CA8B;            /* mov ax, 0xCA8B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = MONTHLY_C8AB;            /* mov ax, 0xC8AB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = MONTHLY_C7BB;            /* mov ax, 0xC7BB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = MONTHLY_C6CB;            /* mov ax, 0xC6CB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = MONTHLY_C5DB;            /* mov ax, 0xC5DB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = LEDGER_C3FB;            /* mov ax, 0xC3FB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = MONTHLY_C30B;            /* mov ax, 0xC30B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = MONTHLY_C21B;            /* mov ax, 0xC21B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = MONTHLY_C12B;            /* mov ax, 0xC12B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = MONTHLY_C03B;            /* mov ax, 0xC03B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xF0);              /* mov ax, 0xF0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = LEDGER;            /* mov ax, 0xC4EB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x10);              /* mov ax, 0x10 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ARRAY_BFCB;            /* mov ax, 0xBFCB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ARRAY_BB24;            /* mov ax, 0xBB24 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_6FB8;            /* mov ax, 0x6FB8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = WORK_LO;            /* mov ax, 0xBAD4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = CASH_LO;            /* mov ax, 0x5C3A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_6FBC;            /* mov ax, 0x6FBC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = PENS;            /* mov ax, 0x4384 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xC8);              /* mov ax, 0xC8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVED_PEN_TABLE;            /* mov ax, 0xB91C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = LAND_TYPE;            /* mov ax, 0x6FAE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_BA96;            /* mov ax, 0xBA96 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = STATE_COPY;            /* mov ax, 0x3C5E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = PREV_STATE;            /* mov ax, 0x3C5A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = HUNGER_LO;            /* mov ax, 0x6FC0 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x12);              /* mov ax, 0x12 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = FOOD_STORE;            /* mov ax, 0x6F94 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = BUILDING_COUNTS;            /* mov ax, 0x6FA6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0xC);               /* mov ax, 0xC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = STAFF_COUNT;            /* mov ax, 0x6F88 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = REPORT_PENDING;            /* mov ax, 0x6FB6 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_6FC4;            /* mov ax, 0x6FC4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ADS_BOUGHT;            /* mov ax, 0x689D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = LOAN_LO;            /* mov ax, 0xBFBB */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = REPORT_FLAGS;            /* mov ax, 0xBFBA */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = FEED_BOOST;            /* mov ax, 0xBFB9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = DAILY_EVENTS_DONE;            /* mov ax, 0xBF5C */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = EVENTS_DONE;            /* mov ax, 0xBF5A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_BFB7;            /* mov ax, 0xBFB7 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ARRAY_BFA3;            /* mov ax, 0xBFA3 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_BFA1;            /* mov ax, 0xBFA1 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_3D17;            /* mov ax, 0x3D17 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_3C60;            /* mov ax, 0x3C60 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = EVENT_TIMER;            /* mov ax, 0xBF9D */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = EVENT_FLAG;            /* mov ax, 0xBF9B */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = HIRE_TYPE;            /* mov ax, 0xBF99 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = HIRE_PENDING;            /* mov ax, 0xBF97 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = VISITORS_LO;            /* mov ax, 0xBFDF */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x32);              /* mov ax, 0x32 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ARRAY_BF65;            /* mov ax, 0xBF65 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_6FDC;            /* mov ax, 0x6FDC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_6FC9;            /* mov ax, 0x6FC9 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SELECTION;            /* mov ax, 0x6BFE */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SELECTION_MODE;            /* mov ax, 0xBF24 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x14);              /* mov ax, 0x14 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ARRAY_BEFC;            /* mov ax, 0xBEFC */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x8);               /* mov ax, 0x8 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = ADS_ACTIVE;            /* mov ax, 0xBF4E */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_5852;            /* mov ax, 0x5852 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_5854;            /* mov ax, 0x5854 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x2);               /* mov ax, 0x2 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_5858;            /* mov ax, 0x5858 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x4);               /* mov ax, 0x4 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ds);                    /* push ds */
    cpu->ax = SAVE_585A;            /* mov ax, 0x585A */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x64);              /* mov ax, 0x64 */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, cpu->ss);                    /* push ss */
    cpu->ax = (uint16_t)((uint16_t)(cpu->bp - 0x8A)); /* lea ax, word ss:[bp+-0x8A] */
    push16(cpu, cpu->ax);                    /* push ax */
    push16(cpu, bp16(cpu, 0x8)); /* push word ss:[bp+0x8] */
    push16(cpu, bp16(cpu, 0x6)); /* push word ss:[bp+0x6] */
    far_call(cpu, SEG_28FF, fn_197AD); /* call 195E:01CD */
    pop_args(cpu, 0xA); /* add sp, 0xA */
    cpu->ax = (uint16_t)(0x1);               /* mov ax, 0x1 */
    cpu->sp = (uint16_t)(cpu->bp);           /* mov sp, bp */
    cpu->bp = (uint16_t)(pop16(cpu));        /* pop bp */
    far_return(cpu);                         /* retf */
}

void fn_29FEE(CPU *cpu) { write_save_game(cpu); }

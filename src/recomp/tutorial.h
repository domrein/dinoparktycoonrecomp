/*
 * tutorial.h - optional guided opening tutorial (port behavior).
 *
 * Gated behind settings_tutorial() (Options -> TUTORIAL, DINO_TUTORIAL,
 * saved in work/port.cfg, default on). With the option off, every hook is
 * a no-op and the original game flow is unchanged.
 *
 * At the start of a new game (right after the bank loan approval), the
 * player chooses between:
 *   - Guided opening: walks step-by-step through 1 plot of Desert ($500),
 *     a Wood fence ($1,000), 1 Tour Guide ($900), 1 Ornithomimus ($1,250),
 *     and Grass & Flowers ($18, 0% spoilage in Desert), blocking wrong
 *     choices with an explanation.
 *   - Skip: unlocks every mall shop immediately and suppresses opening
 *     speech bubbles so all purchases are open.
 *
 * Loading a save sets the tutorial inactive and never alters save files.
 */
#ifndef DINO_TUTORIAL_H
#define DINO_TUTORIAL_H

#include <stdint.h>

struct CPU;

typedef enum {
    TUTORIAL_INACTIVE = 0,
    TUTORIAL_PENDING  = 1,
    TUTORIAL_SKIPPED  = 2,
    TUTORIAL_GUIDED   = 3
} TutorialMode;

typedef enum {
    TUT_STEP_LAND  = 0,
    TUT_STEP_FENCE = 1,
    TUT_STEP_STAFF = 2,
    TUT_STEP_DINO  = 3,
    TUT_STEP_FOOD  = 4,
    TUT_STEP_READY = 5
} TutorialStep;

/* Lifecycle hooks. */
void tutorial_on_new_game(void);
void tutorial_on_load(void);
TutorialMode tutorial_mode(void);
TutorialStep tutorial_current_step(struct CPU *cpu);

/* Bank opening: after the loan message, ask Guided vs Skip. */
void tutorial_on_bank_opening(struct CPU *cpu);

/* Mall (start_day_report): adjust shop lock table before CLOSED signs draw. */
void tutorial_on_mall_locks(struct CPU *cpu);

/* Mall (start_day_report): adjust speech-bubble type & handle completion. */
void tutorial_on_mall_report(struct CPU *cpu);

/* Mall (start_day_report place_panel): provide custom speech-bubble text in
 * STRING_BUF (returns 1 with DX:AX set, or 0 to use original STRINGS.DAT). */
int  tutorial_mall_bubble_text(struct CPU *cpu);

/* Click guards (return 1 if click was blocked and handled, 0 to proceed). */
int  tutorial_mall_block_click(struct CPU *cpu, uint16_t id);
int  tutorial_land_block_click(struct CPU *cpu, uint16_t id);
int  tutorial_store_block_click(struct CPU *cpu, uint16_t id);
int  tutorial_staff_block_click(struct CPU *cpu, uint16_t id);
int  tutorial_dinomart_block_click(struct CPU *cpu, uint16_t id);
int  tutorial_food_block_click(struct CPU *cpu, uint16_t id);

#endif

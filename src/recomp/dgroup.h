/*
 * dgroup.h - DGROUP offsets whose reads and writes have been traced.
 *
 * Offsets are from DS. Lifted code keeps the number until the function
 * that uses it is rewritten. New code uses the name.
 *
 * DG_MUSIC and DG_SFX are the on/off bytes the Escape dialog toggles.
 * DG_MUSIC_HW and DG_SFX_HW are set while sound starts; a toggle is a
 * no-op while the matching hardware byte is 0. DG_ANIM is the Animation
 * checkbox. DG_MUSIC_VOL is 0..0xB. DG_SCAN is the word park_frame reads
 * for Escape (1) and the slash shortcut (0x35).
 *
 * DG_STACK_LIM is the word a prologue compares with SP. The overflow
 * call runs when that word is at or below SP. DG_DIALOG is the far
 * pointer of the dialog run_dialog is showing (segment at the next
 * word). DG_CTRLS is the far-pointer table of control handlers,
 * indexed by the control's type.
 *
 * DG_SCROLL is the park's horizontal scroll. A checkbox hit rectangle
 * adds it to x. DG_FONT is the far pointer of the font fn_0DBF1
 * selected (segment at the next word). DG_FONT_ID is the id checkbox
 * passes to fn_0DC3F so that font is current. DG_PAINTING is 1 while
 * run_dialog walks its controls; checkbox skips the cursor restore
 * while that word is set.
 *
 * DG_IN_DIALOG is 1 while run_dialog is inside a dialog. A second
 * call returns 0 in AX without entering. DG_RESULT is the control id
 * run_dialog returns in AX when the dialog closes.
 *
 * DG_CURSOR_X/Y/W are the rectangle fn_06939 stores after drawing the
 * cursor. DG_CURSOR_SAVED is set to 1 then; fn_06A12 clears it and
 * blits that rectangle back. DG_CURSOR_H is the cursor height byte
 * fn_071EF stores from the font and fn_06A12 clips against 200.
 */
#ifndef DINO_DGROUP_H
#define DINO_DGROUP_H

#define DG_MUSIC     0x3DEA
#define DG_SFX       0x3DEB
#define DG_SFX_HW    0x3DEC
#define DG_MUSIC_HW  0x3DED
#define DG_ANIM      0x3DFE
#define DG_MUSIC_VOL 0x3DFF
#define DG_SCAN      0x9AB3
#define DG_STACK_LIM 0x3DE4
#define DG_DIALOG    0xA2D6
#define DG_CTRLS     0x42A8
#define DG_SCROLL    0x3DEE
#define DG_FONT      0x97F9
#define DG_FONT_ID   0x9AAB
#define DG_PAINTING  0x42A4
#define DG_IN_DIALOG 0x429E
#define DG_RESULT    0x42A6
#define DG_CURSOR_X     0x00A9
#define DG_CURSOR_Y     0x00AB
#define DG_CURSOR_W     0x00AD
#define DG_CURSOR_SAVED 0x00AF
#define DG_CURSOR_H     0x7BC3
/* clear_object_lists (fn_0BB0B) zeros the 16-byte object-record count (records at ds:0x95FD). */
#define DG_OBJ_COUNT  0x3C54
/* clear_object_lists (fn_0BB0B) zeros the 10-byte icon-record count (records at ds:0x9139). */
#define DG_ICON_COUNT 0x3C56
/* clear_object_lists (fn_0BB0B) sets this to 0xFFFF: no current object group. */
#define DG_OBJ_GROUP  0x95F3

#endif

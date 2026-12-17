# fn_24ECF (linear 0x24ECF)

Cleaned body of 234B:199F. It adds, removes or swaps the item in a 20-byte slot record at ds:0xB91C (item +0xE, count +0x10), shows message 0x68 or 0xC8 through show_message_box when the change is refused, redraws the page 2 panel (draw_page2_message_panel, fn_24DF9) with the item name or empty, calls fn_1D253(slot), and returns the item that left or was added. The name assign_slot_item is inferred from behavior, as are the field names. fn_24ECF stays as a one-line shim.

## Why this function

Widescreen slice 3, rank 63: survey category C (one 0xC8 hit, "200 pushed together with a data pointer"). Depth 1; callees fn_031FF, fn_195ED, fn_13336 (show_message_box), fn_05BE8, fn_24DF9 (draw_page2_message_panel) and fn_1D253.

## Behavior

Far, two argument words: slot [bp+6], item [bp+8] (0xFFFF = remove).

- Record far ds:(0xB91C + slot*0x14) (imul leaves the high word in DX).
- item 0xFFFF: count != 0 gives SI = slot item, count - 1, and slot item = 0xFFFF when it reaches 0.
- slot item != item: count > 1 (signed) shows message 0x68; else swap (SI = old item), count = 0 if the new slot item is 0xFFFF, else 1.
- slot item == item: count < 2 (signed) gives count + 1 and SI = 0xFFFF; else message 0xC8.
- Message: fn_13336(fn_195ED(id), 0, 0, 0).
- SI != 0xFFFF: fn_05BE8(ss:bp-0x6A, fn_195ED(0xDF), far ds:[SI*0x1A + 0x453A]); fn_24DF9(5, ss:bp-0x6A). Else fn_24DF9(0xFFFF, 0:0).
- fn_1D253(slot); AX = SI; flags from add sp, 2.

## Callers checked

- Direct callers: fn_25216 and fn_28C00 (per the survey), plus the dispatch entry. The test compares everything.

## Test

src/recomp/fn_24ECF_test.c, 4000 cases on src/recomp/test/harness.h with FID_STUB_031FF and recording stubs for the five callees (address and every argument word, scripted AX, BX, CX, DX, ES). Compared: every CPU field, the whole memory image and the event log.

## Deviations from original

None.

## Name

assign_slot_item, inferred: it puts an item into a slot (or takes one out), refusing a third copy or a swap away from a doubled slot. What the slots and items are in the game is not traced.

Widescreen: no screen constant. The survey hit 0xC8 is message number 200 (fn_195ED string id), named MSG_SLOT_FULL with a comment so step 3 does not route it through screen.h.

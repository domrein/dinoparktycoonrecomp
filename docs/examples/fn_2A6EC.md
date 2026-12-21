# fn_2A6EC — save_game_to_slot (inferred)

Linear address 0x2A6EC.

## Behavior

Near call (push cs / call near), entry 28FF:16FC. Arguments:
  ss:[bp+0x6]            index into the slot byte array
  ss:[bp+0x8]:[bp+0xA]   far pointer to the save name
Frame of 0x18 bytes: FILE * at [bp-4], ds:0x7053 far at [bp-8], file
name at [bp-0x18]. Called from fn_2954F (save/load dialog handling).

  check_save_path(2)
  sprintf(&[bp-0x18], ds:0x7075 "dinosg.%03d", slot byte ds:[0xBF36][index])
  file = open_file(&[bp-0x18], ds:0x7081 "wb+")
  fwrite(ds:0x7053 "DINOSG", strlen("DINOSG"), 1, file)
  write_save_game(file, name) (near)
  close_file(file)
  check_save_path(1)
  return 1

## Test

`src/recomp/fn_2A6EC_test.c`, 4000 cases: Near (SEG_28FF:16FC), writes the save file "dinosg.%03d" for a slot. fn_031FF, check_save_path, fn_05BE8 (sprintf), open_file, fn_05EE3 (strlen), fn_04A5F (fwrite), write_save_game (fn_29FEE) and close_file are recording stubs. The slot byte array pointer ds:0xBF36 usually points at 0x3000:0x2000. Stack at `8000:F000`. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

none

## Name

save_game_to_slot, inferred from behavior. fn_2A6EC stays as a one-line shim in save_game_to_slot.c.

# fn_0C6A6 — game_startup (inferred)

Linear address 0x0C6A6.

## Behavior

game_startup.c - cleaned body of fn_0C6A6 (linear 0x0C6A6).

Far, entry 0C6A:0006. Arguments: argc ss:[bp+6] (DI) and the far
argv pointer ss:[bp+8]:[bp+0xA]. Frame of 0xB4 bytes. SI and DI are
saved. Stack check. Called from the C runtime start (recomp_000.c).

The game's startup, which ends by running the game and exiting:
  [bp-5] = 1 (read dino.cfg). Drive fn_01699(): if <= 1 (signed; A: or
    B:), print "This program must be installed on a hard drive" and
    exit(0); else byte ds:[0x3DE7] = 0.
  free memory fn_023A1() + 0x00040B28 -> [bp-0x1E]; if it is below
    0x00083590 (32-bit signed/unsigned compare), print "You need %ld
    more bytes free to play." and exit(0).
  [bp-0x22] = 0x0008C000; fn_028B0(0x12B2, 0xD88);
  getcwd fn_04CB2(ds:0x9A0A, 0x50); strcat "\\";
  split argv[0] (fn_04266); build ds:0x99BA from its drive and
    directory (fn_0423B); strcpy ds:0x996A = ds:0x99BA;
    check_save_path(1); split ds:0x99BA; build ds:0xCD10 with
    "product.pf"; fn_2E79A(0x14A, 1, ds:0x9806).
  ds:[0x3C4A] = video adapter fn_1B55B(); unless it is 3 or 4, print
    "This program can only run on an MCGA or VGA system" and exit(0).
  for i = 1 .. argc-1 (signed): argv[i]
    length 1: letter = toupper(argv[i][0]) - 'M'; if 0..9 (unsigned),
      jump table cs:0x578: M -> ds:[0x3C4A] = 3; R -> [bp-5] = 0;
      S -> word ds:[0x3DFA] = 1; V -> ds:[0x3C4A] = 4; others ignored.
    otherwise: strcpy ds:0x996A = argv[i]; uppercase (fn_06115); unless
      it ends in '\\' or is "X:", strcat "\\"; unless it is "X:",
      chdir: on failure print "Invalid path '%s'" and exit(0), else
      getcwd into ds:0x996A; check_save_path(2): if 0, print
      "Invalid path '%s'" and exit(0).
  strcpy [bp-0xB4] = get_path_buffer(2); strcat "dino.cfg".
  if [bp-5] != 0: [bp-5] = (fn_033BB(path, 0) == 0).
  if [bp-5] == 0: strcpy [bp-0xB4] = ds:0x99BA; strcat "config.exe";
    fn_03211(path).
  fn_034EB();
  strcpy [bp-0xB4] = get_path_buffer(2); strcat "dino.cfg";
  [bp-5] = (fn_033BB(path, 0) == 0); if 0: print "Unable to create
    configuration file '%s'." and exit(1).
  file = fopen(path, "rb"); read 0x15 bytes into ds:0x8E7C, drop the
    last char; ds:[0x3DEC] = ds:[0x3DEB] = (strcmp with "NONE" != 0);
    read 0x15 bytes into ds:0x8E68, drop the last char; ds:[0x3DED] =
    ds:[0x3DEA] = (strcmp with "NONE" != 0); fclose.
  check_save_path(1); fn_01B3C(fn_01D09(0, 0)).
  if fn_0D825() != 0: clear ds:[0x3DEC], ds:[0x3DED], ds:[0x3DEB],
    ds:[0x3DEA]. If word ds:[0x3DFA] != 0: clear ds:[0x3DEB], ds:[0x3DEA].
  fade_out_palette; fn_2E634 (swap file).
  if ds:[0x3DEC] != 0 and [bp-0x1E] < [bp-0x22] (32-bit): ds:[0x3DEC] =
    0, ds:[0x3DEB] = 1.
  init_graphics_driver; run_game_state_machine; fn_08A72;
    exit_with_farewell.

The near calls within segment 0C6A (check_save_path, get_path_buffer,
fn_0D825, run_game_state_machine, exit_with_farewell) are push cs /
call near (written with near_call after the push cs). The lifted body
runs on past its retf into the jump table cs:0x578 decoded as
instructions and the next function. The tail cannot run from this
entry and is kept verbatim, as is the unreachable duplicate
"jmp 0x031E" after the V case (not represented).

The name game_startup is inferred from behavior. fn_0C6A6 is a
one-line shim.

src/recomp/fn_0C6A6_test.c runs a verbatim lifted copy beside this body.

## Test

Fidelity test for game_startup (fn_0C6A6).
Far routine, arguments argc ss:[bp+6] and far argv ss:[bp+8]. All
callees are recording stubs, including exit (fn_01604), the state
machine and exit_with_farewell, so every stub returns and the run ends.
Stub quirks: far_strlen_or_zero (fn_05EE3) returns a random length 0..4,
so one-character options and paths both occur; toupper (fn_01D61)
returns a random letter 'M'..'V', a neighbour or random, so every jump
table case is reached; fn_01699 returns a random drive; fn_023A1
returns a random 32-bit free-memory value. The jump table at
cs:0x578 (SEG_0C6A) is poked with the original entries 0x022E, 0x0324,
0x021E, 0x0225, 0x0236. argc is -1..5, or 0..7 when random. argv is placed at
ds:0x1000 with entries pointing at short strings near ds:0x1100 that
are "M".."V", "m", paths like "C:\\DIR" or "C:", sometimes ending in
a backslash. Path bytes ds:[0x996A + k] are random. ds:[0x3DE4] is 0 on
a quarter of the cases else 0xFFFF. DS is 0x2000, the stack at
8000:F000. Full CPU (including flags), full memory image and event logs
compared against the verbatim lifted copy (whose unreachable tail never
runs).

## Deviations from original

none

## Name

game_startup, inferred from behavior. fn_0C6A6 stays as a one-line shim in game_startup.c.

# Decomp strategy

How this repo moves from a static recompilation to code a person can read,
fork, and change. It builds on the conventions already in `todo.md` and
`src/recomp/longmath.h`; where this file and `todo.md` ever disagree,
`todo.md` wins and this file gets fixed.

Status: guidance. Nothing in this document changes game code.

## 1. Target and goal

- **Platforms.** The port targets SDL2 on **macOS and Linux**. The macOS build
  is the one that works today (the `Makefile` uses `clang`, `pkg-config
  sdl2`, and `-framework AudioToolbox`). **Linux builds too** (PR #2, merged into main as 8b235b7): `make -j8 bin/dinopark` and `make test` work on Linux with clang and SDL2; music is silent there for now.
  Until it lands, keep new readable code free of macOS-only APIs, and keep
  pure logic in files that build with plain
  `gcc -std=c17 -O1 -Wall -Wextra -Isrc/recomp` and no SDL, so it tests on
  either OS.
- **Goal.** Replace lifted functions with readable C that behaves the same,
  one function at a time, until a gameplay tweak (cash, admission,
  attendance, a screen layout) is a small edit in a named function instead of
  a hunt through an address.
- **Non-goal.** Improving the game. A decomp slice preserves behavior,
  including bugs. A bugfix that restores original behavior is its own commit
  (see todo.md, Working rules).
- **The original game stays out of the repo.** Do not commit `original/`,
  `bin/`, `work/`, art, music, saves, or anything from the install
  directory. This also applies to Ghidra exports: they contain game code.
  Keep them local, and paste only the few lines a review needs. The one
  standing exception is the short pseudocode of the worked examples in
  `docs/examples/` (section (b) of each); do not commit anything more.

## 2. What the lifted code looks like

Knowing the shape makes the rewrite mechanical. From `src/recomp/gen/`:

- One C function per original routine, named by linear address (`fn_04801`),
  all taking `CPU *cpu`. Registers, flags, and memory are fields of `CPU`
  (`cpu.h`). Every instruction is one line with the original x86 in a
  trailing comment, e.g. `mem_write16(cpu, cpu->ds, 0x260, cpu->ax); /* mov word ds:[0x260], ax */`.
  **That comment is the best assembly we have in the repo.**
- `cpu->cs = SEG_xxxx; RECOMP_ENTER("fn_xxxxx");` opens each function.
- Branch targets are `L_fn_XXXXX_OOOOOO:` labels with `goto`. Labels keep
  their names (todo.md).
- A near call pushes a return marker and calls the C function:
  `push16(cpu, 0xFFFF); fn_04801(cpu);`. The callee ends with
  `cpu->sp += 2; return;` for `ret`, or `sp += 2+N` for `ret N`. A far
  return pops IP and CS and calls `recomp_dispatch` unless IP is `0xFFFF`
  or `0`. So **stack effects are part of the contract**: how many bytes the
  callee pops decides what the caller sees in SP.
- Flags are computed eagerly with `flags_add16`, `flags_sub16`,
  `flags_cmp16`, `flags_logic16`, `flags_shift16`, and read with
  `cc_e`, `cc_ne`, `cf`, `zf`.
- `jmp word cs:[bx+TABLE]` was lifted to `recomp_dispatch(...); return;`.
  That is the class of bug that caused the Fences-tab fix (todo.md).
- The dispatch table (`recomp_dispatch.c`) is keyed by linear address.
  Indirect calls (`call far word ds:[...]`) go through it, so a function
  can have callers a text search for `fn_XXXXX(cpu)` will not find.
- Memory is flat (`mem[(seg<<4)+off]`). VGA writes go through
  `RECOMP_MEM_HOOK` (Mode X planes, `vline.c`).

## 3. Principles

0. **Docs first.** Updating the documentation and instructions (this doc,
   `todo.md`, the README, the example write-ups) is always the first step,
   before any code change. A slice that changes how we work lands its doc
   change first, then the code.
1. **The lifted body is the spec** until the readable C matches it for
   registers, stack, flags a caller can observe, memory, and return
   (todo.md).
2. **Name and body are separate commits.** The name commit changes the C
   name, the prototype in `recomp_all.h`, the pointer in
   `recomp_dispatch.c`, the `RECOMP_ENTER` string, and every call site.
   The dispatch key stays the linear address. Labels `L_fn_XXXXX_*` stay,
   and so does the lifted body. The body commit comes later.
3. **A name is earned.** From a traced read, a traced write, or a caller
   (todo.md). A guessed name stays off the tree: an address beats a wrong
   word. A name that only restates what the code compares (e.g. "tests for
   backslash or slash") is easier to earn than a role ("normalizes the
   path"). Prefer the former until callers prove the latter.
4. **No improvements, no guesses.** Every change in a slice is justified from
   the lifted line or its asm comment. Anything uncertain goes under Open
   questions in the log, and the symbol keeps its address name.
5. **One slice per commit.** Tested, committed, and pushed on its own. A
   diagnostic does not ride along with a fix.
6. **Port behavior stays behind Options** and defaults on (todo.md). Decomp
   slices add no new switches.
7. **Readability experiments are tracked examples, not decomp.** A plain-C
   reading that drops flag, stack, or segment fidelity (for example
   `is_path_separator` in `src/recomp/examples/fn_04801_readable.c`, the
   plain reading of `fn_04801`) lives in `src/recomp/examples/` with its own
   test under `make test`, a header comment saying it is not
   behavior-preserving, and nothing in the dispatch table points at it. A
   name inferred from observed behavior rather than a symbol, debug info, or
   a traced caller is marked as inferred in that comment and in the log, and
   it does not count as earning the name for the address symbol.
   Exception, 2026-12-14: Paul authorized names inferred from behavior for
   five helpers once their verified bodies passed the fidelity test
   (`near_strlen` 0x01DD7, `far_strlen` 0x00AEA, `far_strlen_or_zero`
   0x05EE3, `huge_ptr_cmp` 0x01AFF, `long_shr` 0x017DD). Each name is
   marked inferred in its source comment, its write-up in `docs/examples/`,
   and the log. For these the old lifted code stays in a comment above the
   cleaned body in the tree, as Paul asked (see 5.5).
8. **Tests: which comes first depends on the kind of code.**
   - *Readability experiments* are test-driven: write the test first, stating
     the intended behavior, and only then write the plain-C implementation
     that makes it pass.
   - *Verified, behavior-preserving cleaned functions* get a test derived from
     the lifted code (a verbatim copy of the lifted body run side by side with
     the cleaned one, as `src/recomp/fn_04801_test.c` does). That test checks
     fidelity to the assembly; it does not drive the design.

## 4. Picking the next function

Work bottom-up, so every function is understood before the function that
calls it.

1. **Leaves first.** A function with no `fn_*(cpu)` calls, no `int`, no
   `dispatch_far`, no `port_*`. Short ones are the cheapest wins. To list
   candidates, count lines per function in `gen/recomp_*.c` and filter out
   lines that call something.
2. **Helpers with many callers next.** A helper called from seven places
   gives seven chances to confirm its meaning (and seven places where a
   readable name pays off).
3. **Then callers of what is already done.** Once a helper has a name, the
   function that uses it becomes legible.
4. **Same-file / same-segment neighbors.** The Borland runtime sits low
   (`fn_0481C`, a path routine, and the `fn_0172F` division helpers are in the first few KB) and a library tail sits high (`fn_2F...` and `fn_30...`, segment `2EE1`); game logic is in between. Library
   routines are the best candidates for `longmath.h`-style replacement.
5. **Skip for now:** anything with an indirect jump table that returns
   (todo.md, "Check the other indirect jumps"), anything that polls hardware
   in a loop, and anything whose callers are all unknown.

Record the choice and the reason in the log before starting.

## 5. Per-function procedure

Each step is one checklist item. Do not skip the log.

### 5.1 Read

1. Open the lifted function. Read the asm comments top to bottom and write
   the x86 out (the comments are the source; say so in notes).
2. List **every register the function reads before writing** (inputs) and
   **every register, flag, and memory location it leaves changed** (outputs)
   (the contract). Include `SP` delta and which registers are preserved
   (`push`/`pop` pairs, `BP` restore).
3. Note the calling convention at the call sites: how many words are pushed,
   who pops them (`ret N` vs `add sp, N`), and what the caller reads
   afterward.

### 5.2 Trace

4. **Callers:** `grep -n "fn_XXXXX(cpu)" src/recomp/gen/*.c src/recomp/*.c`,
   then check `recomp_dispatch.c` and `recomp_all.h` for the address. Look
   for indirect calls: far-pointer calls (`call far word ds:[...]`) and
   dispatch tables, and say so when you could not rule them out.
5. **At each caller, record what happens right after the call.** Which
   registers does it read? Does it overwrite the flags before using them
   (`or ax, ax`, then `jne`)? That decides which flags are observable.
6. **Reads and writes of globals:** `grep -n "0xBAD4" ...` for each DGROUP
   offset the function touches. A name for a global needs at least one traced
   read and one traced write, or a caller that proves its use. Record it in
   `dgroup.h` (new code uses the name; lifted code keeps the number until
   that function is rewritten) and in the log's field table.
7. Cross-reference **Ghidra pseudocode** when Paul supplies it. Treat it as a
   second opinion on types and structure, not as the spec: it is a decompile
   of the original executable and can be wrong, while the lifted body is what
   actually runs. When Ghidra and the lift disagree, the lift wins and the
   disagreement goes under Open questions.

### 5.3 Rewrite

8. **Rename locals and temporaries** only when the use is visible in the
   code. `cpu->ax` loaded from `ss:[bp+4]` and compared with `0x5C` is an
   argument, not "ax". Use names that say what the value is
   (`arg_char`, `row_stride`), never what you hope it is.
9. **Prologue and epilogue become implicit.**
   `push bp; mov bp, sp ... pop bp; ret N` becomes a C function with
   parameters. `sub sp, N` becomes locals. The stack effect does not vanish:
   it moves to one place, the ABI shim (5.4), which keeps reading arguments
   at the same `ss:[sp+k]` and popping the same number of bytes.
10. **Register shuffling becomes expressions.**
    `mov ax, [..]; add ax, K; mov [..], ax` is `*p += K`. Keep integer
    widths: 16-bit math wraps at 16 bits (`(uint16_t)`), 8-bit `cbw`
    sign-extends (`(int16_t)(int8_t)`), `shl` by a count >= 16 is 0.
    Do not widen a type because it "reads better".
11. **Flags.** Keep only the flags a caller can observe. Prove "unobservable"
    from step 5 (every caller overwrites or ignores them) and write the proof
    in the notes. If you cannot prove it, set them exactly as the lift did,
    using the same `flags_*` helper. If the final flags are provably a
    constant, a single call that reproduces them is acceptable and should be
    commented with the reason.
12. **Loops.** `rep stosw`, `loopnz`, and `jcxz` become `for`/`while`.
    Preserve the terminating register values if a caller can read `CX` or
    `DI` afterward (`vline.c` is the worked example: the original stops when
    `di` wraps to 0, and the loop count is exclusive of the lower end).
    `RECOMP_TICK(cpu)` stays on a back-edge that waits on memory another
    thread changes.
13. **Jump tables become `switch` statements.** `jmp word cs:[bx+T]`
    with the table after the function's `retf`: read the table words (they
    are in the original image, which stays local; the lift does not carry them), confirm every target is a
    label inside this function, and write `switch (bx)` over the table
    index values (`0, 2, 4, 6` are word offsets). `default` must do what a
    word the table does not list did in the original; if unknown, keep the
    dispatch there and add an Open question. todo.md's `fn_1B5D1`,
    `fn_20345`, `fn_205B0`, `fn_23514`, and the Fences fix are the
    existing examples. If a target is a real different function, leave the
    dispatch.
14. **Calls inside the function** stay as calls to `fn_XXXXX` (or their new
    name). Do not inline a callee. Push the same arguments in the same order.
15. **Preserve out-of-line behavior** such as `recomp_div0` paths and the
    `DG_STACK_LIM` prologue check unless todo.md says otherwise. If the
    prologue in the lift calls the stack-overflow routine, keep that
    behavior.

### 5.4 Keep the symbol

16. The address symbol remains as a **one-line tail** that unpacks the
    arguments from the CPU, calls the readable function, and writes back
    results and `SP` (the `longmath.c` / `vline.c` pattern). The
    dispatch key and every existing call site are untouched. Callers move to
    the readable function in later commits; the shim is deleted when the last
    caller has moved.
17. The readable function is plain C: arguments in, value out. No `CPU`.
    Logic that is pure goes in its own file so it builds without SDL.

### 5.5 Review form: old code stays above the new

18. During review, show the old lifted code in a comment block directly above
    the new code, with each change numbered and justified from the asm
    comment (`docs/examples/` is where such a write-up lives). The tree
    commit that lands the body drops the comment block; git history keeps the
    lifted code. *(This split is a proposal; confirm with Paul.)*

### 5.6 Verify

19. **Pure logic gets a unit test** in the style of `longmath_test.c` and
    `vline_test.c`: no window, no game image. Put a verbatim copy of the
    lifted function in the test (or call the lifted symbol if it links
    standalone), run both over every input you can enumerate or a seeded
    random sweep, and compare AX, DX, SP, BP, segment registers, flags
    (masked to the ones callers observe), and the stack bytes. The test also
    documents the contract: assert the `SP` delta explicitly.
    Add the test to the `test:` target in the `Makefile` in the same
    commit as the body.
20. **Screen and dialog code** cannot be unit-tested without the game image.
    Build the game (`make -j8 bin/dinopark` on macOS or Linux; Linux landed in
    PR #2) and exercise the path that calls it, from a replay if one
    exists (`sweep` / `monkey` / fixed click lists in `runtime16.c`).
    Check that the screen paints, controls respond, and the dialog returns
    the same control id. The commit message says what was exercised.
21. **Name commit check:** build, and the game should behave the same.
    Nothing else changes.

### 5.7 Log

22. Update `cleanup-log.md` in the same commit: the function row (name,
    address, file, date, notes), any new field in the field table (with the
    evidence: the lines that read and write it), the resolution table if the
    function touched a screen constant, and Open questions. A log entry
    states what was proved and how; things not proved go in Open questions.

## 6. Where Ghidra fits

The original executable is not in this repo, so Ghidra exports live outside
it. Use Ghidra for: variable types, struct layouts for DGROUP offsets, and
spotting the C-level shape of a loop. Do not use it to decide behavior: it
drops results that live only in flags or in registers it does not see
(see the six examples, section (b) of each, for what it lost).

### Ghidra exports

A full Ghidra pseudocode export for every recomp function is generated
locally and stays **out of the repo** (it is decompiled game code):

- Export: `/workspace/dino-park-tycoon/ghidra-export/` on the box. One file
  `fn_XXXXX.c` per function, named by the recomp linear address and headed
  by its Ghidra `segment:offset`; `index.md` (address, Ghidra name, status
  ok / partial / failed); `all.c`.
- Ghidra project: `/workspace/dino-park-tycoon/ghidra-project/`
  (program `DINOPARK.EXE`, already analyzed).
- Regenerate: `tools/ghidra/run.sh`. It runs Ghidra 12.x headless (needs
  JDK 25) in two passes: `DinoCreateFunctions.java` imports the EXE with the
  Old-style DOS Executable (MZ) loader, language `x86:LE:16:Real Mode`, creates a
  function at every `fn_XXXXX` in `src/recomp/gen/recomp_all.h` that analysis
  would not find, and auto-analyzes; `DinoExport.java` decompiles every
  function and writes the files. Paths are overridable by environment
  variables (see the header of the script).
- Address mapping: recomp linear address L = Ghidra address `1000:0000 + L`,
  that is physical `0x10000 + L`. The MZ loader puts the load image at
  segment 0x1000, and the recomp addresses are offsets into the load image
  (EXE file offset minus the 0x4800-byte header). Ghidra's MZ loader makes one
  block per code segment, so the same byte can be shown as `1000:4801` or,
  for later blocks, as e.g. `1693:0009` (= `1000:6939`). The segments in
  `recomp_all.h` (`SEG_0693`) correspond to Ghidra's `1693` (+0x1000).
  Relocated segment words differ by 0x1000 from the file bytes.
- Not everything decompiles: some functions are partial (the decompiler hit
  bad instruction data, an indirect jump, or a stack it could not track) and
  a few fail. `index.md` lists each status.

Paul supplies or regenerates exports as needed; the write-up of a function
pastes only that function's pseudocode, verbatim, and notes where it
disagrees with the verified behavior.

## 7. Commit and PR hygiene

- One slice per commit; a name and a body are two commits (todo.md).
- Commit with a one-shot author. Do not change git config. Do not force-push.
- Run `make test` for logic. Run `make -j8 bin/dinopark` when a file the
  game links changes.
- Never add files from the original game. If a diff shows game assets or
  an export of original code, stop.

## 8. Widescreen (guidance only)

Widescreen already exists as a port option: with it on, the window fills the
display and the 4:3 picture stays centered with black bars (README,
`video.c`). The scene-by-scene "draw past column 320" work in todo.md is
separate and **not part of this document or this PR. No widescreen edits are
made here.**

When that work starts, find every hardcoded geometry assumption **first** and
**list the findings in the log before changing anything**:

1. Search host code and lifted code separately; they use different spellings.
   Constants: `320`, `0x140`, `200`, `0xC8`, `64000`, `0xFA00`,
   `199`, `0xC7`, `319`, `0x13F`, `80` (Mode X plane stride, 320/4),
   `0x2C` / `0x2E` in `vline.c` (stride and window table), `0x50`.
   Segment `0xA000` / `VGA_SEGMENT` / `0xA0000`. In lifted code the same
   numbers appear as `cmp ..., 0x140`, `mov cx, 0xFA00`, `mul`/`shl`
   by 6 and 8 (y × 320 = (y << 8) + (y << 6)), and `rep stosw` counts of
   `0x7D00`.
2. Search for **resolution checks**: compares against `0x140`/`0xC8` followed
   by a conditional jump (a clamp or a clip), scroll limits (`DG_SCROLL` /
   `ds:0x3DEE` stops at `0x140` per todo.md), and mouse range setup
   (`int 0x33` min/max position calls, if the game makes them).
3. Record each hit in the log's *Screen resolution findings* table: location,
   the constant or check, what it means, and status (`found` / `confirmed`
   / `not a screen value`). A `320` might be a byte count, not a width.
   Confirm from the surrounding lines before labeling it.
4. Only after the list exists and Paul has seen it are edits made, one scene
   at a time (todo.md), each behind the existing widescreen option.

Suggested first pass (read-only):

```
grep -nE "0x140|0xC8|0xFA00|0x7D00|\b320\b|\b200\b|64000|0xA000" src/*.c src/recomp/*.c src/recomp/*.h
grep -nE "cmp.*(0x140|0xC8|0x13F|0xC7)" src/recomp/gen/recomp_*.c | head -200
```

## 9. Open items for this strategy

- Confirm whether review-form comment blocks (5.5) should ever land in the
  tree or only in `docs/examples/`.
- Decide where `make test` additions for decomp slices should live as the
  number of tests grows (one binary per file today).
- Linux has no music backend yet (silent stub); FluidSynth or the ALSA
  sequencer would plug into the same three music functions.

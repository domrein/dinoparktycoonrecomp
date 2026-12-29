# Decomp playbook

The operational handoff for turning Dino Park Tycoon's lifted code into
readable, then native, C. An agent or person picking this up cold should be
able to resume from this file, `docs/LEDGER.md` and the latest
`cleanup-log.md` entry alone.

This file is the *how*. The *why* and the rules are in
[DECOMP_STRATEGY.md](DECOMP_STRATEGY.md); the working rules are in
[todo.md](../todo.md) (`todo.md` wins any disagreement, then the strategy,
then this file; fix whichever is wrong). Six worked examples show the loop end
to end; read one before your first function:

| Example | What it shows |
|---|---|
| [fn_01DD7](examples/fn_01DD7.md) `near_strlen` | the simplest full loop: docs, test, body, name, shim |
| [fn_00AEA](examples/fn_00AEA.md) `far_strlen` | far pointer args, ES clobber |
| [fn_05EE3](examples/fn_05EE3.md) `far_strlen_or_zero` | null check, two exit paths |
| [fn_01AFF](examples/fn_01AFF.md) `huge_ptr_cmp` | result only in flags (a caller reads them) |
| [fn_017DD](examples/fn_017DD.md) `long_shr` | register-only result (DX:AX), a body that runs past `retf` |
| [fn_04801](examples/fn_04801.md) `is_path_separator` | the first worked example; its cleaned body is in the game and it stays the example (decision 5) |

Status: guidance. Nothing in this document changes game code.

## 0. The fidelity standard (read first)

Paul, 2026-12-14: "we don't need to be purists. We don't care if we have a bug
for bug reproduction." The standard is to preserve **observable game
behavior**, not exact machine state (strategy principles 1, 4, 7, 8).

- **Compare what callers consume:** return values (AX, DX:AX, or another
  register a caller reads), out-parameters, memory and global writes, port I/O
  and interrupt calls, SP, and the screen/frame. Do not compare scratch
  registers or flags no caller reads. A flag a caller *does* read still counts
  (fn_01AFF: callers branch on its flags, so they are its result).
- **Narrowing what you compare needs evidence:** list the callers you checked
  (`grep -n "fn_XXXXX\|0xXXXXX" src/recomp/gen/*.c` plus the dispatch and
  driver-table slots in [GLOBALS.md](GLOBALS.md)) and what each reads after the
  call. Write that list on the docs page. If a function is reachable through
  `recomp_dispatch` or a driver slot you cannot enumerate, compare everything.
- **Quirks may be dropped or fixed**, but every one is declared: in the commit
  message, the PR body, and the docs page under a **"Deviations from
  original"** heading, each with the asm line, the old behavior, the new one,
  and why no caller depends on it. Undeclared differences are bugs.
- **Old code still goes commented above** the cleaned body in the tree, and
  **tests are still required**, written test-first where the test states
  intended behavior. Cleaned and readable versions may converge into one;
  separate `_plain` readability experiments are no longer written
  (decision 3).
- The six examples were done under the stricter full-CPU rule. They stay
  valid; you do not need to redo them.

## 1. Work order

**Leaves first, up the call graph; widescreen-relevant functions first within
a level.** A leaf only calls the stack check `fn_031FF` (if anything) and does
no indirect dispatch, so it can be tested without stubbing anything. Once a
function's callees are cleaned (or at least understood), it becomes the next
easiest.

The ledger computes this for you:

- `depth` = 0 for a leaf; otherwise 1 + the max depth of its callees, over
  the strongly connected components of the call graph (mutual recursion
  collapses to one level; `recursive=yes` marks those).
- `order` sorts by depth, then widescreen-relevant first, then the widescreen
  top-10 rank, then balance-relevant, then the balance top-10 rank, then size
  (smallest first). Order 1 is the next function to take if nothing else is
  going on.

**Picking the next function:**

0. **First, the host re-check** (decision 4): the 15 hand-written `host`
   bodies that predate this playbook (longmath, vline, dino_impl, dialog) are
   re-checked against the current standard before new leaves are taken on.
   For each: find the lifted original in git history (the body was removed
   from `gen/` when the host body landed), write a fidelity test with a
   verbatim lifted copy that compares observable behavior (section 0), run it,
   and put any deviation on a docs page under "Deviations from original".
   These rows carry the status `host-recheck` until done; then each becomes
   `cleaned-verified` (or `named` if it already has a name; section 9,
   decision 8). Batches of 1-5.
1. Open `docs/LEDGER.md`, "Next 40 by order". Take the first row whose status
   is `lifted` and that nobody has an open PR or branch for
   (`gh pr list --state open`, `git branch -r`).
2. Skip a row and note it in Open questions if it hits a stop condition
   (section 7): timing changes, self-modifying code, or no way to test it.
   Mark it `blocked` in `tools/ledger/status.csv` with the reason.
3. Prefer batching 1-5 *related* functions in one PR (for example the
   Mode X primitives that all read `cs:[0x2C]`), but never more than five.
4. Widescreen top 10 come first even when they are not leaves:
   fn_17C46 (rank 5) is at depth 11 because it calls fn_071EF; take it with
   fn_071EF stubbed (section 4) rather than waiting.

5. **Balance functions come right after the widescreen-relevant ones**
   (Paul, 2026-12-15: users want widescreen and play balance at the top of
   the list). [balance-survey.md](balance-survey.md) lists them (ledger
   columns `balance`, `bal_category`, `bal_rank`, from
   `tools/ledger/balance.csv`). Once the widescreen slices are done, work
   the frozen list `/workspace/dino-park-tycoon/balance-slices.csv`, rank
   order first, like the widescreen top 10: a deep ranked function such as
   fn_2DC93 is taken with its callees left as shims. Name each VARS.DAT
   read (index enum plus an accessor over `ds:0xBFC7`) as you clean it.
   Balance *changes* stay separate PRs behind the Options economy switch.

Hot spots worth knowing up front: `fn_0B099` (stride setter, 32 callers),
`fn_09429` (Mode X window setup), `fn_0765B` (cursor rectangle, 15
instructions) are orders 1-3. Each is small and drives the widescreen work in
[WIDESCREEN_GUIDE.md](WIDESCREEN_GUIDE.md).

## 2. The ledger

Files:

| File | What |
|---|---|
| `docs/ledger.csv` | one row per function, machine-readable |
| `docs/LEDGER.md` | totals, column docs, next 40, widescreen top 10, every non-lifted or named row |
| `tools/ledger/gen_ledger.py` | the generator (Python 3, no dependencies) |
| `tools/ledger/status.csv` | **the hand-maintained status overrides** (address, status, note) |
| `tools/ledger/widescreen.csv` | widescreen categories, hit counts and top-10 rank from the survey |

Regenerate with `make ledger` (or `python3 tools/ledger/gen_ledger.py`).
Everything except status and widescreen is computed from the tree: names from
`recomp_all.h` and the dispatch table, instruction counts from the `/* asm */`
comments, callees/callers from direct `fn_XXXXX(` calls, indirect sites from
`dispatch_far` and non-return `recomp_dispatch`, the memory-write and port/int
flags from `mem_write*` / `stos` / `movs` and `in` / `out` / `int` (or a port/int host hook) in the body.

**Statuses** (in `status.csv`; anything not listed is `lifted` or, for a
hand-written body outside `gen/`, `host-recheck`):

| Status | Meaning | Who sets it |
|---|---|---|
| `lifted` | generated body in `src/recomp/gen/`, untouched | default |
| `cleaned-verified` | readable body in the tree, old code commented above, fidelity test in `make test`, PR merged; still `fn_XXXXX` | the body PR |
| `named` | cleaned-verified *and* renamed; `fn_XXXXX` is now a one-line shim to the name | the name PR |
| `native` | Phase 2: real C arguments and return, no `CPU *` in its signature; a CPU-ABI shim remains only for lifted callers and the dispatch table | the native PR |
| `blocked` | stopped on a guardrail (section 7); the note says why and what is needed | whoever stopped |
| `host-recheck` | hand-written host body that predates this playbook (longmath, vline, dino_impl, dialog). It must be re-checked against the current standard: a fidelity test of observable behavior against the lifted asm, with any deviations documented (decision 4, work order step 0) | default for a host-only body |
| `host` | a pre-playbook host body that has been re-checked, for one that does not fit `cleaned-verified` or `named`; today no row uses it | after the re-check |

A name on a `lifted` row (escape_menu, park_frame, text_edit,
escape_menu_callback) means the symbol was renamed before cleaning; the body is
still lifted.

**Updating:** in the same PR that changes a function, edit its row in
`tools/ledger/status.csv` (status and a short note with the PR number and
anything a successor needs, e.g. "name inferred; Deviations: 1"), run
`make ledger`, and commit `status.csv`, `docs/ledger.csv` and `docs/LEDGER.md`
together. Do not hand-edit the generated files.

**Resume protocol** (a new session, or after a crash):

1. `git fetch && git status`; read the last entry of `cleanup-log.md` and
   `gh pr list --state open`.
2. If there is an open PR of yours, finish it (section 3, steps 9-12) before
   starting anything.
3. If there is a local branch with no PR: read its commits; whatever step is
   missing is the next one.
4. Otherwise `make ledger` on main and take the next row (section 1).
5. Never assume the generated ledger is current; regenerate it.

## 3. The per-function loop

One function (or a batch of up to five) per branch, `decomp/fn_XXXXX`.
Commits, in order:

1. **Read the lifted code and asm.** Find the body with
   `grep -n "void fn_XXXXX" src/recomp/gen/*.c` (or the `file` column).
   The trailing `/* asm */` comment on each line is the ground truth. Note
   args (`[bp+6]` onward for far calls, `[bp+4]` for near), the stack-check
   prologue, every `ret`/`retf` and what it pops, memory and port access, and
   callees.
2. **Read Ghidra as a second opinion** (section 5): types, loop shape, likely
   struct offsets. Never to decide behavior.
3. **Find the callers** and write down what each consumes after the call
   (section 0). This decides what the test compares.
4. **Docs first** commit: `docs/examples/fn_XXXXX.md` (copy the layout of an
   example): what it does, args and returns, callers checked, the plan, any
   intended deviations, the proposed name and its evidence.
5. **Fidelity test** commit (test-first): `src/recomp/fn_XXXXX_test.c` with a
   *verbatim* copy of the lifted body (renamed `lifted_fn_XXXXX`), and the
   harness from section 4. Make it compile and pass against the lifted copy
   alone; add it to `TESTS` in the Makefile.
6. **Clean** commit: the readable body. Rules from strategy 5.3: implicit
   prologue/epilogue, real locals with names, jump tables as `switch`, loops
   as loops, the stack check kept as a call (or deleted only as a declared
   deviation). Put the old lifted code in a comment block directly above it.
   Move the body out of `gen/` into its own file in `src/recomp/` (add it to
   `SRC` in the Makefile) and delete it from the gen file. The test now
   compares the lifted copy with the cleaned body.
7. **Verify:** `make test` passes; the game builds (`make -j8 bin/dinopark`)
   and boots headless (section 6) for 15 s with no new failure; for screen
   code, exercise the path (`DINO_KEYS` / `DINO_CLICK`) and compare frames.
8. **Name** commit, separate: rename to the earned or inferred name (section 5),
   leave `fn_XXXXX` as a one-line shim (`void fn_XXXXX(CPU *cpu) { name(cpu); }`),
   point the dispatch entry and prototype at it, add a `/* 0xXXXXX */` comment
   on the prototype. Nothing else changes in this commit.
9. **Docs page** final: results, "Deviations from original" (or "None"),
   naming evidence, open questions. Add any new globals to
   [GLOBALS.md](GLOBALS.md) (`dgroup.h` only for traced ones).
10. **Ledger:** edit `tools/ledger/status.csv`, `make ledger`, commit.
11. **PR:** `gh pr create` with the summary, callers checked, deviations,
    what was exercised, and anything for the reviewer or Paul.
12. **Review and merge** (decision 6): request a review from a reviewer bot.
    Merge with `gh pr merge --merge` after it approves and `make test` is
    green. A PR that is a stop-and-ask case (section 7) goes to Paul instead. Add a
    `cleanup-log.md` entry.

### Branches, PRs and merges (Paul, 2026-12-15)

Every agent lands its own work. For each function (or batch of up to five):

1. Work on **one branch per function** (or per batch), `decomp/fn_XXXXX`,
   branched from `origin/main`.
2. Before opening the PR, and again right before merging, **rebase on
   `origin/main`** (`git fetch && git rebase origin/main`).
3. Run **`make ledger`** (commit any regenerated ledger files) and
   **`make test`**, and check that every listed test actually ran (below).
4. **Open a PR** (`gh pr create`). A pushed branch without a PR does not
   count as delivered: nobody reviews it, and it is left for someone else
   to find and land.
5. Once the checks pass, **merge it yourself** with `gh pr merge --merge`
   (decision 6: routine PRs are reviewed by a reviewer bot; stop-and-ask
   cases still go to Paul and are not merged before he answers). Then add
   the `cleanup-log.md` entry.

Do not push branches without a PR, and do not leave finished work on a
branch or an unmerged PR for someone else to catch up on. On 2026-12-15 a
catch-up had to land 35 such branches one at a time.

**Conflicts when rebasing:**

- `docs/ledger.csv` and `docs/LEDGER.md` are generated. Never hand-merge
  them: take either side, make sure `tools/ledger/status.csv` keeps every
  row from both sides (it is hand-maintained; a conflict there is resolved
  by keeping all rows, one per address), then run `make ledger` and commit
  the regenerated files.
- `docs/GLOBALS.md`: when rows conflict, **keep both sides' notes**, never
  just one side. Merge the text of both versions into the row (drop only
  exact duplicates). An earlier catch-up merge kept one side and dropped
  notes; they had to be restored in PRs #47 and #49.
- Other files: resolve by hand, keeping both sides' intended changes.

**`make test` count check.** A Makefile mix-up once left `make test`
building the tests without running them (fixed in PR #23). `make test`
now does this check itself. Every test binary is listed once, in the
`TESTS` variable in the Makefile. `make test` builds those binaries and
runs exactly that list in one shell loop, so `make -j` cannot change what
runs or the order it is counted in. Each test that is started leaves a
marker file in `bin/test-ran/` (cleared at the start of the run). At the
end, `make test` counts the marker files and compares that with the
number of binaries in `TESTS`. It prints `make test: N/M tests ran` and
fails if the two differ, if `TESTS` is empty, or if any test failed. A
new test is added by adding its binary to `TESTS` (plus its build rule);
there is no separate list of run lines to keep in sync.

## 4. Test harness patterns

What exists today (copy from `src/recomp/fn_01DD7_test.c` or
`fn_017DD_test.c`):

- a verbatim lifted copy beside the cleaned body;
- two CPU states with separate memory buffers seeded identically (random
  seeds plus enumerated edge cases);
- a `recomp_dispatch` stub that records `seg:off` (enough for `retf` and
  stray dispatches);
- full memory compare and a `same_cpu` that compares every register, flags
  and SP (the strict form; narrow it per section 0 when callers allow);
- built by the `test:` target: `clang -std=c17 -O1 -Wall -Wextra -Isrc/recomp`,
  one binary per test, no SDL and no game image.

Patterns for the harder cases. **Built** means an example exists in the tree;
**to build** means nobody has written it yet. Build each once as a shared
header (`src/recomp/test/harness.h`, added with fn_0016A: recording port/int/dispatch/far-slot stubs, an optional fn_031FF stub, two seeded CPUs and images, full compare) the first time a function needs
it, and reuse it.

| Case | Pattern | State |
|---|---|---|
| Callees: stub | The test links only the test file and the cleaned file, so every `fn_XXXXX` the body calls must be defined in the test. Define a stub that records the call (address, SP, args read from the stack) and applies a fixed, documented effect (set AX, pop the frame for a `retf` callee). Compare the call logs of the two runs | to build (`fn_031FF` is the common one: stub as a no-op or a recorded check) |
| Callees: real | For a callee that is already cleaned and pure, link its file. For a lifted leaf, paste its verbatim body into the test as well | to build |
| Globals and memory | Full snapshot of both memory buffers, then a diff that reports the first differing linear address and the global name from GLOBALS.md. The existing tests compare the whole buffer but only report pass/fail | partly built; the reporting diff is to build |
| Port I/O and `int` | `port_in8`/`port_out8`/`port_in16`/`port_out16`/`int_handler` are declared in `runtime16.h` and not linked into tests. Define recording versions in the test: append (kind, port, value) to a log; feed reads from a scripted queue. Compare the two logs in order | to build. Needed for every Mode X primitive (Map Mask writes to 0x3C4/0x3C5) |
| VGA memory | Tests build without `RECOMP_MEM_HOOK`, so `A000:` writes go to flat memory. Flat writes plus the port log (which plane mask was set before each write) is an exact record of what reached the screen; that is enough to compare. Do not link the planar hook into tests | design decided, nothing to build beyond the port log |
| Far calls through a slot (`call far ds:[0xA2xx]`) | `dispatch_far` is declared in `runtime16.h`; define a recording stub in the test (slot value read, `seg:off`, SP). The cleaned code must read the same slot at the same point. If the callee's effect matters to the rest of the body, emulate it in the stub and document that | to build |
| `recomp_dispatch` on a computed target | Record and compare `seg:off` (exists) | built |
| Body that runs past its `retf` | Lifted bodies sometimes continue past the last `retf` into the next routine's bytes (fn_017DD). Decide per function and write it on the docs page: (a) the tail is unreachable (no jump into it, no dispatch entry, no Ghidra-only function there) -> drop it as a declared deviation; (b) it is another entry point (in `recomp_dispatch.c` or in the Ghidra index as ghidra-only) -> it stays a separate function; (c) unsure -> keep it verbatim and mark the boundary `/* BOUNDARY: undecided */` | decided case by case; fn_017DD is the example |
| Screen and dialog paths | No unit test; headless game run (section 6) | partly built |

## 5. Ghidra and naming

### Ghidra exports (second opinion only)

As they landed in PR #9 (merged 1831557):

- Scripts: `tools/ghidra/` (`DinoCreateFunctions.java`, `DinoExport.java`,
  `run.sh`, `README.md`; JDK 25, Ghidra 12.2). The output contains decompiled
  game code and stays **out of the repo**.
- Output: `/workspace/dino-park-tycoon/ghidra-export/` (`fn_XXXXX.c`,
  `index.md`, `all.c`); project in `/workspace/dino-park-tycoon/ghidra-project/`.
- Mapping: recomp linear L = Ghidra physical `0x10000 + L` (shown as
  `1000:L` for the first 64 KB; segments appear per block, so SEG_0693 shows
  as `1693:`). `index.md` lists all 940 recomp entries plus the 34 functions
  only Ghidra found.
- Coverage: 892 ok, 36 partial, 12 failed.
- Blind spots, all seen in the examples: it drops flag-only results
  (fn_01AFF), register outputs other than AX (CX in fn_01DD7, DX in
  fn_017DD), ES clobbering, and assumes DF is clear. The asm wins every time.
- Short pseudocode excerpts may appear in the docs pages; never the full export.

### Naming policy

- **Names are earned** from traced reads, writes or callers (strategy
  principle 3). The docs page lists the evidence (file:line of the reads and
  writes, or the callers and what they do with the result).
- **Inferred names** (from what the function does, without a proving caller,
  symbol or debug info) are **standard practice** for every function
  (decision 1, Paul 2026-12-14). Mark them "inferred" in a source comment,
  on the docs page, and in [GLOBALS.md](GLOBALS.md) where the name is a
  global. The five helpers (`near_strlen`, `far_strlen`,
  `far_strlen_or_zero`, `huge_ptr_cmp`, `long_shr`) and
  `is_path_separator` (fn_04801) carry the mark.
- **Traced names** (from symbols, debug info, or callers that prove the use)
  do not need the mark.
- Globals follow the same rule: [GLOBALS.md](GLOBALS.md) holds likely and
  uncertain names; `src/recomp/dgroup.h` gets `DG_*` defines only for traced
  ones.
- Style: `snake_case` verbs for functions (`set_plane_stride`), nouns for
  globals; keep the address in a comment on the prototype forever.

## 6. Phase 2: native C

Phase 1 (above) produces readable code that still takes `CPU *` and talks to
the emulated stack and memory. Phase 2 removes the CPU from signatures.

- **Shape:** `uint16_t near_strlen(const uint8_t *s)` style: real arguments
  and returns, no `CPU *`. The CPU-ABI entry stays as a shim
  (`void fn_XXXXX(CPU *cpu)` reads args from the stack, calls the native
  function, writes AX/DX/flags as callers need) so lifted callers and the
  dispatch table keep working. Address shims are the bridge; delete one only
  when no lifted caller and no dispatch or driver-table entry reaches it.
- **Memory:** game memory stays one flat buffer until data structures are
  mapped; native code takes typed pointers into it, and globals are reached
  through `dgroup.h` accessors. Mapping DGROUP to structs comes from
  [GLOBALS.md](GLOBALS.md).
- **Order:** the same leaves-first order. A function goes native only after
  it is `named` and all its callees are `named` or `native`.
- **Testing changes:**
  - *Native-signature tests:* call the native function directly with C values
    and compare against the lifted copy driven through a CPU state (the
    Phase 1 test, reused as the oracle).
  - *Whole-game regression:* needed once whole call chains go native.
    What exists: headless boot (on a machine with no display the game cannot
    open a window and falls back to scripted input; `SDL_VIDEODRIVER=dummy`
    has not been tried and may keep the window path live), `work/vga_exit.bmp` and `work/best_frame.bmp`
    at exit, `DINO_WATCHDOG`, scripted keys (`DINO_KEYS`), clicks
    (`DINO_CLICK` fixed lists, `sweep`, `monkey,SEED`), frame capture every N
    ms (`DINO_FILM`, up to 60 BMPs in `work/film_NNN.bmp`), and the traces
    `DINO_PORTTRACE`, `DINO_TRACE`, `DINO_DUMPDG`, `DINO_WATCH`.
    **To build:** a deterministic clock (timers and input keyed to frame
    count, not wall time), input record/replay keyed to frames, a per-frame
    hash log, golden-frame storage outside the repo (frames are game art), a
    comparison tool, and a `make regress` target that runs a set of replays
    and diffs hashes.
- Phase 2 done for a function = status `native`; for the project = `gen/` is
  empty and `runtime16` is reduced to the platform layer (SDL video, audio,
  input, files).

## 7. Guardrails

- **PR size:** 1-5 functions per PR. One topic per PR.
- **Stop and ask Paul** (mark the row `blocked`, write the question in the
  log's Open questions and the PR) for:
  - timing-sensitive code: retrace polls (port 0x3DA), PIT/`int 8` handling,
    busy-wait loops, anything that counts ticks, except as allowed below;
  - self-modifying code: writes into instruction bytes (data kept in the code
    segment, like `cs:[0x2C]`, is fine);
  - anything you cannot test by section 4 or 6;
  - any behavior change beyond a declared, caller-checked deviation
    (section 0);
  - **any widescreen behavior change**: those belong to the implementing
    agent and need Paul's go-ahead (see the widescreen guide).
- **Timing waits (Paul, 2026-12-29):** timing waits may be cleaned without
  asking when the timing stays exactly the same. Keep the same clock or port
  reads and re-reads, the same comparisons (including width, carry/borrow and
  wrap behavior), the same calls inside the loop and the same exit conditions,
  and cover the wait in the fidelity test. Changing any timing still needs
  Paul's approval. Examples: fn_0ACEC and fn_13638.
- **Reviewer bot for routine PRs** (decision 6). Routine means anything that
  is not a stop-and-ask case: cleaned bodies, names (inferred names are
  standard practice), declared deviations, test harness and Makefile
  additions, host re-checks, ledger updates. Flow: open the PR with
  `gh pr create`, request a review from a reviewer bot, and merge with
  `gh pr merge --merge` after it approves and `make test` passes.
- **Paul reviews only the stop-and-ask cases:** behavior changes, widescreen
  behavior changes, anything untestable, and policy changes. A `blocked`
  decision also goes to Paul. Until he answers, the row stays `blocked`.
- **Never commit game files:** no `DINOPARK.EXE`, data files, Ghidra
  exports, screenshots or captured frames. Check `git status` before every
  commit; `.gitignore` covers `bin/`, `work/`, `original` and the game's data
  extensions (`*.exe`, `*.pic`, `*.bmp`, `*.xmi`, ...), but `git add -A` is
  still never safe: add files by name.
- **Git:** commit as
  `git -c user.name=DinoDev -c user.email=dinodev@users.noreply.github.com commit`;
  do not change git config; never force-push; merge with
  `gh pr merge --merge`.
- **Docs first:** policy and plan changes land as their own docs commit
  before code.

## 8. Definition of done

**Per function (Phase 1):**
- docs page in `docs/examples/` with callers checked, plan, results and
  "Deviations from original" (or "None");
- fidelity test in `make test`, comparing what callers consume, passing;
- cleaned body in its own file, old lifted code commented above, removed from
  `gen/`;
- separate name commit (earned, or inferred and marked) with the `fn_XXXXX`
  shim;
- new globals in GLOBALS.md (traced ones in `dgroup.h`);
- ledger row updated; game builds and boots headless; PR merged; log entry.

**Per function (Phase 2):** native signature, native test passing, shim only
where lifted callers or dispatch still need it, regression run unchanged; the
old-code comment block is removed from the tree (git history and
`docs/examples/` keep the original; decision 2).

**Project:**
- every ledger row `named` or `native` (none `lifted` or `host-recheck`,
  every `blocked` resolved);
- `src/recomp/gen/` empty; the dispatch table only holds shims that real
  indirect callers need;
- GLOBALS.md covers every DGROUP offset the code touches, mapped to structs;
- whole-game regression replays green;
- the widescreen work (guide) implemented by its owner on top of the cleaned
  code, behind one config point.

## 9. Decisions (2026-12-14)

Paul answered the six open items on 2026-12-14. They are policy now; the
sections above follow them.

1. **Inferred names are standard practice.** Names inferred from behavior are
   allowed and must be marked "inferred" in a source comment, the docs page
   and GLOBALS.md where relevant. Names traced from symbols or callers do not
   need the mark. (Section 5.)
2. **Phase 2 drops the old-code comment.** When a function goes native C, its
   old-code comment block is removed from the tree. Git history and the
   `docs/examples/` pages keep the original. Until then it stays commented
   above the cleaned body. (Strategy 5.5.)
3. **Separate `_plain` readability experiments are dropped** going forward
   and are no longer part of the loop. The existing experiment files
   (`src/recomp/examples/*_readable.c`, their `*_plain_test.c` tests, and
   `is_path_separator_test.c`) stay as history and keep running in
   `make test`; they are not deleted.
4. **The 15 `host` bodies are re-checked** against the current standard: a
   fidelity test of observable behavior against the lifted asm, with any
   deviations documented. This is the first work item (section 1, step 0);
   the ledger marks them `host-recheck`.
5. **fn_04801's cleaned version goes into the game and remains the worked
   example.** It is named `is_path_separator` (inferred). The readability
   experiment that used that symbol is renamed `is_path_separator_plain`
   when it lands.
6. **A reviewer bot handles routine PRs.** Paul reviews only stop-and-ask
   cases: behavior changes, widescreen behavior changes, anything untestable,
   and policy changes. Flow: open the PR, request a review from a reviewer
   bot, merge after approval and a passing `make test`. (Section 7.)

### Decisions (2026-12-15)

7. **Every agent opens and merges its own PRs** (Paul, 2026-12-15). One
   branch per function, rebased on `origin/main`, `make ledger` and
   `make test` run, a PR opened, and merged by the same agent with
   `gh pr merge --merge` once the checks pass. No pushing branches without
   a PR, and no leaving merged-ready work for someone else to catch up on.
   Conflicts: regenerate the ledger files with `make ledger` instead of
   hand-merging them; in `GLOBALS.md` keep both sides' notes, never just
   one side. After `make test`, confirm the number of tests run matches
   the number listed in `TESTS`; `make test` checks this itself and
   fails on a mismatch. Stop-and-ask cases still go to Paul
   (decision 6). (Section 3, "Branches, PRs and merges".)
8. **Status of a re-checked host body** (clarification, 2026-12-15, recorded
   while catching up the overnight branches): after the host
   re-check (decision 4), the row becomes `named` if the body already has a
   name in the tree (today `set_control`, `checkbox` and `run_dialog` in
   `dialog.c`, whose dispatch entries already use those names), and
   `cleaned-verified` otherwise (today the other 12: longmath, `vline.c`
   and `dino_impl.c`, which keep their `fn_XXXXX` names). Do not invent a
   name just to reach `named`; a later name commit moves it to `named`
   as usual. `status.csv` already follows this, so no row changes.

# Play-balance survey

Survey date: 2026-12-15 (MT). Base: main at e8cfa57 (rebased onto 086ea6b before merge). This is research only: no gameplay code changed.
The ledger carries the result in `tools/ledger/balance.csv` (columns `balance`, `bal_category`, `bal_rank` in `docs/ledger.csv`).
The format follows [widescreen-survey.md](widescreen-survey.md).

Paul's priority: **widescreen and play balance at the top of the list**. This page lists the functions and data that set the game's balance, so they can be decompiled right after the widescreen-relevant ones and later made tunable.

Line numbers and `ds:` offsets refer to the lifted code in `src/recomp/gen/recomp_*.c` (asm in the trailing comments) and to DGROUP (DS = 0x3020). The EXE file offset of `ds:X` is `X + 0x34A00` (MZ header 0x4800 + 0x30200).

## How the search was done

- Parsed the asm comments of all 891 lifted bodies. Every access through the VARS.DAT far pointer `ds:0xBFC7` was collected. There are three forms: `les R, [0xBFC7]` followed by `es:[R+off]`; `mov R, [0xBFC7]` reusing ES; and `mov es, [0xBFC9]; add R, [0xBFC7]` for indexed tables. The index expression of each indexed table was recorded.
- Mapped every `get_string` call (`fn_195ED`, `call 195E:000D`: opens STRINGS.DAT, seeks to index x 4, returns the string) to its STRINGS.DAT index. That anchors functions to the messages they print: the bank, payroll, escapes, disasters and the rest. 36 functions pass a constant index. 23 sites compute it (for example month name = 0x75 + month); those were read by hand.
- Cross-referenced every `ds:` operand, with direction (read, write, read-modify-write, indexed), and dumped the static DGROUP tables those functions index from the EXE.
- Built a direct call graph from the `name(cpu)` calls in the lifted C.
- Used Ghidra pseudocode (`ghidra-export/fn_2B10F.c` and others) only as a second opinion. It drops the arguments of the long-math helpers `fn_0163F` (32-bit multiply) and `fn_01736` (32-bit divide), so the asm was used for every number below.

Confidence words: **traced** = the read and the arithmetic are in the asm. **inferred** = the arithmetic is traced but the game meaning comes from a nearby string, a table's shape, or what the values look like. That evidence is given each time. Anything not decoded says so. No value on this page is guessed: each one was read from the file or the EXE.

## Where the balance lives (summary)

| Place | What | Tunable without decomp? |
|---|---|---|
| **VARS.DAT** (external, 364 bytes = 91 little-endian int32) | Starting cash and loan, opening admission, the whole attendance model (random factor, species/pen bonuses, ticket price bands, seasons, parking capacity, first-year boost), staff ratios, hunger penalty, concession model, birth/death/escape/event chances, tax %, loan payment, license and repaving fees | **Yes.** It is loaded into a far buffer and read in place, and `src/recomp/economy.c` already rewrites 4 of the slots |
| **DGROUP constant tables** in DINOPARK.EXE (static initialized data, read-only in the code) | Species table (price, size, diet, food), pen price per land type, food prices, fence/building/advertising prices, staff wages | **Yes**, by patching guest memory after start, the way economy.c patches the VARS buffer. None of these tables has a writer in the lifted code |
| **Constants in code** (scattered immediates) | Year-0 +20 seasonal bump and its <= 80 test, -10 satisfaction steps, /7 and cap 5 in the hunger penalty, /12 in escape odds, 90% auction payout, 5% bid step, rand % 100 rolls, month 6 license fee | No: needs the function decompiled (or a named constant) first |
| STRINGS.DAT (external, 242 strings) | Text only (messages and hints). Useful as anchors | Not balance |
| DINOSG.000-007 (saves, 4153 bytes each), TOPTEN.DAT | Saved games (README: the QUICKSTART save is a gentler start) and the high-score table (10 x 25 bytes: name + int32 score) | Not balance data; a save is only a starting state |
| No difficulty setting | None found in the strings, VARS.DAT or the EXE strings. The 3 land types are the only built-in variable: they index the seasonal attendance, pen price and concession tables | - |

Money units: cash is whole dollars and ticket prices are cents. fn_2B10F adds visitors x price / 100 to cash, and the price screen formats `$%d.%02d` (fn_2197A).

## The simulation step (call structure)

```
fn_0B73A  scene runner (38 callers, every screen). Calls the two steps below; exactly when is not traced
├── fn_2DC93  simulation step (daily, inferred from string 76 "came to see the park yesterday" in fn_22A6D)
│   ├── fn_2B10F  attendance + admission revenue          (rank 1)
│   ├── fn_2BB56  concession sales (+ fn_2BAE7)          (rank 5)
│   ├── fn_2C1BE  concession helper
│   ├── fn_2B864  payroll                                 (rank 6)
│   ├── fn_2C335  feeding / hunger                        (rank 10)
│   ├── fn_2CA76  vandals, vet-less deaths
│   ├── fn_2CD45  random events and fees                  (rank 8)
│   ├── fn_2D380  escapes (+ fn_2D269)                    (rank 9)
│   ├── fn_2DB46  carnivore eats a neighbour
│   ├── fn_27B6F  auction proceeds for removed dinos
│   ├── fn_25852 / fn_2E3ED  bank limit and loan payment
│   └── strings 129, 134, 138, 152 (bills warning, loan paid, overeating, foreclosure)
└── fn_2D817  quarter/period end (strings 28-31). Managers, ads activation, auction removal (179)
    ├── fn_2C621  births
    └── fn_2C849  year end: income tax, vet-less deaths, vandals
fn_1C6F8 also calls fn_2DC93 (mall menu screen; why is not traced).
fn_28FF0  loads VARS.DAT; its body runs on into fn_290BC, the new-game init (also called on its own; 6 callers)
```

Time counters: ds:0xCCFE month (strings 117-128 = 0x75 + month), ds:0xCCFA quarter 0..3, ds:0xCCFC year (0 = first year). fn_290BC resets all three, and fn_2D817 / fn_2DC93 advance them.

## 1. VARS.DAT (external data file)

- Loader: `fn_28FF0` (recomp_013.c:5821). It allocates 0x16C bytes, stores the far pointer at **ds:0xBFC7/0xBFC9**, opens `vars.dat` (ds:0x6FFC), and reads 0x5B (91) items of 4 bytes. On a short read it prints "Invalid vars.dat file (read %d vars, wanted %d)" (ds:0x7021). A missing file prints "Can't find file vars.dat".
- The table stays in that buffer and is read in place by 17 functions. Only fn_290BC copies values out (vars 0 and 1).
- The port already hooks this: `economy_loaded()` runs after the load (recomp_013.c:5893) and rewrites vars 1, 27, 31 and 35 when Options > economy is on (see `src/recomp/economy.c`). The file on disk is not changed.
- 87 of the 91 slots have a reader (vars 68-71 have none that the scan found).

| # | offset | value | readers | role |
|---|---|---|---|---|
| 0 | 0x000 | 5000 | fn_25852, fn_2597F, fn_25E11, fn_28FF0, fn_290BC, fn_2DC93, fn_2E3ED | Starting cash and starting loan. fn_290BC copies it to working cash ds:0xBAD4, committed cash ds:0x5C3A, loan ds:0xBFBB, ds:0x6FB8 and ds:0x6FC4. The bank also uses it as the loan unit: fn_2E3ED divides the loan by it, rounding up, then multiplies by var 80. **traced** |
| 1 | 0x004 | 350 | fn_28FF0, fn_290BC | Opening admission in cents. fn_290BC copies it into all 4 quarterly prices at ds:0xBFCB (dword[4]). 350 is $3.50. **traced** (also economy.c) |
| 2 | 0x008 | 2 | fn_2B10F | Center of the daily random factor r = v2 + rand % (2*v3+1) - v3. Also the final divisor (treated as 1 if it is 1 or less) that produces ds:0xBFBF, which is capped at 0x20. **traced**; what ds:0xBFBF means is not traced |
| 3 | 0x00C | 1 | fn_2B10F | Spread of the daily random factor (see var 2). **traced** |
| 4 | 0x010 | 250 | fn_2B10F | Advertising boost in basis points for slot 0. Attendance is multiplied by (10000 + sum of active slots) / 10000. Slots are active when ds:0xBF4E[i] != 0. fn_2D817 fills ds:0xBF4E from ds:0x689D. **traced math; 'advertising' is inferred** (4 slots, store ad prices at ds:0x6885, string 96) |
| 5 | 0x014 | 500 | fn_2B10F | Advertising slot 1 (see var 4) |
| 6 | 0x018 | 750 | fn_2B10F | Advertising slot 2 (see var 4) |
| 7 | 0x01C | 1250 | fn_2B10F | Advertising slot 3 (see var 4) |
| 8 | 0x020 | 100 | fn_2B10F | Base attraction score: the starting value of ds:0xBFDF before the % bonuses. A score of exactly 100 afterward (no bonus applied) is set to 0. **traced** |
| 9 | 0x024 | 10 | fn_2B10F | +v9 % for each species present in the pens. **traced** |
| 10 | 0x028 | 10 | fn_2B10F | +v10 % for each species with more than one dino (one more compounding step per species). **traced** |
| 11 | 0x02C | 0 | fn_2B10F | +% for each occupied pen, indexed by species size field +0x14. As lifted, the species index used is the **pen loop index**, not the pen's species (verify; may be an original bug). Size 0 |
| 12 | 0x030 | 10 | fn_2B10F | As var 11, size 1 |
| 13 | 0x034 | 20 | fn_2B10F | As var 11, size 2 |
| 14 | 0x038 | 100 | fn_2B10F | x % by the average of pen field ds:0x438E+pen*0x14 over pens with dinos. 0xFFFE = no pen. What the field means is not traced |
| 15 | 0x03C | 125 | fn_2B10F | As var 14 (index 1) |
| 16 | 0x040 | 150 | fn_2B10F | As var 14 (index 2) |
| 17 | 0x044 | 250 | fn_2B10F | Ticket price band 1 limit (cents): if the quarterly price is <= v17, the factor is v18 |
| 18 | 0x048 | 200 | fn_2B10F | Band 1 factor % (200) |
| 19 | 0x04C | 500 | fn_2B10F | Band 2 limit (cents) |
| 20 | 0x050 | 100 | fn_2B10F | Band 2 factor % (100) |
| 21 | 0x054 | 750 | fn_2B10F | Band 3 limit |
| 22 | 0x058 | 50 | fn_2B10F | Band 3 factor % (50) |
| 23 | 0x05C | 975 | fn_2B10F | Band 4 limit (975 = $9.75) |
| 24 | 0x060 | 25 | fn_2B10F | Band 4 factor % (25). **Above v23 no band matches, and the factor is the uninitialized local ss:[bp-8]** (as lifted; open question) |
| 25 | 0x064 | 100 | fn_2B10F | Attendance % for quarter 0, land 0 (index 25 + quarter*3 + land). In year 0, a value <= 80 gets +20. **traced** (economy.c) |
| 26 | 0x068 | 66 | fn_2B10F | Attendance % for quarter 0, land 1 (index 25 + quarter*3 + land). In year 0, a value <= 80 gets +20. **traced** (economy.c) |
| 27 | 0x06C | 33 | fn_2B10F | Attendance % for quarter 0, land 2 (index 25 + quarter*3 + land). In year 0, a value <= 80 gets +20. **traced** (economy.c) |
| 28 | 0x070 | 66 | fn_2B10F | Attendance % for quarter 1, land 0 (index 25 + quarter*3 + land). In year 0, a value <= 80 gets +20. **traced** (economy.c) |
| 29 | 0x074 | 100 | fn_2B10F | Attendance % for quarter 1, land 1 (index 25 + quarter*3 + land). In year 0, a value <= 80 gets +20. **traced** (economy.c) |
| 30 | 0x078 | 66 | fn_2B10F | Attendance % for quarter 1, land 2 (index 25 + quarter*3 + land). In year 0, a value <= 80 gets +20. **traced** (economy.c) |
| 31 | 0x07C | 33 | fn_2B10F | Attendance % for quarter 2, land 0 (index 25 + quarter*3 + land). In year 0, a value <= 80 gets +20. **traced** (economy.c) |
| 32 | 0x080 | 66 | fn_2B10F | Attendance % for quarter 2, land 1 (index 25 + quarter*3 + land). In year 0, a value <= 80 gets +20. **traced** (economy.c) |
| 33 | 0x084 | 100 | fn_2B10F | Attendance % for quarter 2, land 2 (index 25 + quarter*3 + land). In year 0, a value <= 80 gets +20. **traced** (economy.c) |
| 34 | 0x088 | 66 | fn_2B10F | Attendance % for quarter 3, land 0 (index 25 + quarter*3 + land). In year 0, a value <= 80 gets +20. **traced** (economy.c) |
| 35 | 0x08C | 33 | fn_2B10F | Attendance % for quarter 3, land 1 (index 25 + quarter*3 + land). In year 0, a value <= 80 gets +20. **traced** (economy.c) |
| 36 | 0x090 | 66 | fn_2B10F | Attendance % for quarter 3, land 2 (index 25 + quarter*3 + land). In year 0, a value <= 80 gets +20. **traced** (economy.c) |
| 37 | 0x094 | 20 | fn_2B10F | Visitor capacity when there is no parking lot (ds:0x6FAC == 0). Daily visitors are capped at capacity x the daily factor. **traced**; 'parking lot' from string 229 and the store price index 3 |
| 38 | 0x098 | 35 | fn_2B10F | Visitor capacity per parking lot (capacity = v38 x ds:0x6FAC). **traced** |
| 39 | 0x09C | 50 | fn_22A6D, fn_2B10F, fn_2C849, fn_2CA76 | Visitors per security guard (ds:0x6F8C). If visitors > guards x v39, attendance gets -10 (fn_2B10F). Also the vandal checks (fn_2C849, fn_2CA76) and the office report (fn_22A6D). **traced math**; guard role from strings 52, 91 |
| 40 | 0x0A0 | 5 | fn_22A6D | Office report threshold compared with the vet count ds:0x6F8A (string 89). **inferred** |
| 41 | 0x0A4 | 20 | fn_2B10F | Hunger penalty: attendance x (100 - min(ds:0x6FC0 / 7, 5) x v41) / 100. fn_2C335 (feeding) writes ds:0x6FC0. **math traced; 'hunger' inferred** (string 237) |
| 42 | 0x0A8 | 100 | fn_2BB56 | Concession sales parameter (fn_2BB56). Role not decoded |
| 43 | 0x0AC | 500 | fn_2BB56 | Concession parameter, divided by 4 in fn_2BB56. Role not decoded |
| 44 | 0x0B0 | 400 | fn_2BB56 | Concession parameter, divided by 4 and also used as a cap. Role not decoded |
| 45 | 0x0B4 | 80 | fn_2BB56 | Per-stand-kind table indexed 0..1 (food/gift, inferred). Role not decoded |
| 46 | 0x0B8 | 80 | fn_2BB56 | As var 45 |
| 47 | 0x0BC | 25 | fn_2BB56, fn_2C1BE | Multiplied by the count ds:0x6F94[k], k = 0..2. Role not decoded |
| 48 | 0x0C0 | 10 | fn_2BB56, fn_2C1BE | As var 47 |
| 49 | 0x0C4 | 5 | fn_2BB56, fn_2C1BE | As var 47 |
| 50 | 0x0C8 | 50 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land] in the concession code (fn_2BB56, fn_2C1BE). Role not decoded |
| 51 | 0x0CC | 25 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land] in the concession code (fn_2BB56, fn_2C1BE). Role not decoded |
| 52 | 0x0D0 | 0 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land] in the concession code (fn_2BB56, fn_2C1BE). Role not decoded |
| 53 | 0x0D4 | 0 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land] in the concession code (fn_2BB56, fn_2C1BE). Role not decoded |
| 54 | 0x0D8 | 25 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land] in the concession code (fn_2BB56, fn_2C1BE). Role not decoded |
| 55 | 0x0DC | 50 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land] in the concession code (fn_2BB56, fn_2C1BE). Role not decoded |
| 56 | 0x0E0 | 25 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land] in the concession code (fn_2BB56, fn_2C1BE). Role not decoded |
| 57 | 0x0E4 | 0 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land] in the concession code (fn_2BB56, fn_2C1BE). Role not decoded |
| 58 | 0x0E8 | 25 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land] in the concession code (fn_2BB56, fn_2C1BE). Role not decoded |
| 59 | 0x0EC | 0 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land]. The product is added to ds:0x6F9A[kind]. Role not decoded |
| 60 | 0x0F0 | 0 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land]. The product is added to ds:0x6F9A[kind]. Role not decoded |
| 61 | 0x0F4 | 1 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land]. The product is added to ds:0x6F9A[kind]. Role not decoded |
| 62 | 0x0F8 | 1 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land]. The product is added to ds:0x6F9A[kind]. Role not decoded |
| 63 | 0x0FC | 0 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land]. The product is added to ds:0x6F9A[kind]. Role not decoded |
| 64 | 0x100 | 0 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land]. The product is added to ds:0x6F9A[kind]. Role not decoded |
| 65 | 0x104 | 0 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land]. The product is added to ds:0x6F9A[kind]. Role not decoded |
| 66 | 0x108 | 1 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land]. The product is added to ds:0x6F9A[kind]. Role not decoded |
| 67 | 0x10C | 0 | fn_2BB56, fn_2C1BE | 3x3 table [kind*3 + land]. The product is added to ds:0x6F9A[kind]. Role not decoded |
| 68 | 0x110 | 25 | - | No reader found |
| 69 | 0x114 | 25 | - | No reader found |
| 70 | 0x118 | 50 | - | No reader found |
| 71 | 0x11C | 100 | - | No reader found |
| 72 | 0x120 | 25 | fn_2C621 | Birth chance %: rand % 100 < v72 (fn_2C621, string 135). **traced** |
| 73 | 0x124 | 100000 | fn_2D817 | Revenue (or similar) each manager can handle: managers ds:0x6F92 x v73 is compared with a total (string 32). Exactly what is compared is not traced |
| 74 | 0x128 | 1250 | fn_2D380 | Escape odds (out of 10000, then /12) for pen fence type 0. fn_2D380 indexes var 74 + pen field +0xA. With no match the default is 10000. **math traced; 'fence type' inferred** |
| 75 | 0x12C | 1000 | fn_2D380 | Escape odds, fence type 1 |
| 76 | 0x130 | 750 | fn_2D380 | Escape odds, fence type 2 |
| 77 | 0x134 | 500 | fn_2D380 | Escape odds, fence type 3. Also subtracted from the odds when pen field +0xC (electrified, inferred) is set |
| 78 | 0x138 | 3 | fn_22A6D, fn_2D380 | Divisor in the maintenance-staff check (fn_22A6D string 88; fn_2D380 string 34). **inferred** |
| 79 | 0x13C | 37 | fn_2C849 | Annual income tax %: (ds:0x5C3A - ds:0x6FC4) x v79 / 100 (fn_2C849, string 161). **traced math** |
| 80 | 0x140 | 165 | fn_2DC93, fn_2E3ED | Monthly loan payment per var-0 unit of loan (fn_2E3ED, fn_2DC93). **traced math** |
| 81 | 0x144 | 25 | fn_2BB56, fn_2C1BE | Multiplied by ds:0x6FA0[k] in the concession code. Role not decoded |
| 82 | 0x148 | 15 | fn_2C849, fn_2CA76 | Chance % that a dino dies when there are no vets: rand % 100 < v82 (fn_2C849, fn_2CA76, string 164). **traced** |
| 83 | 0x14C | 5000 | fn_25852 | Bank credit ceiling (fn_25852; economy.c calls it the loan ceiling). **traced read** |
| 84 | 0x150 | 10 | fn_2B10F | Tour guides: -v84 to the satisfaction % when ds:0x6F8E == 0. **traced**; strings 139-141 |
| 85 | 0x154 | 5 | fn_2B10F | Tour guides: +v85 for each guide beyond the first, capped at the number of occupied pens. **traced** |
| 86 | 0x158 | 100000 | fn_2CD45, fn_2DC93 | Cash gate. fn_2CD45 random events run only when cash >= v86. fn_2DC93 doubles ds:0xBF63 when cash >= v86. **traced compare**; what ds:0xBF63 means is not traced |
| 87 | 0x15C | 5 | fn_2CD45 | Random-event chance %: rand % 100 < v87 (fn_2CD45). **traced** |
| 88 | 0x160 | 10000 | fn_2CD45 | Parking lot repaving cost per lot (ds:0x6FAC x v88, string 220). **traced math** |
| 89 | 0x164 | 1000 | fn_2CD45 | License fee per dino (sum of pen counts x v89), in month 6 only (ds:0xCCFE == 6), string 219. **traced math** |
| 90 | 0x168 | 150 | fn_2B10F | First-year attendance boost %: x v90 / 100 while ds:0xCCFC (year) == 0. **traced** |

## 2. DGROUP constant tables (inside DINOPARK.EXE)

All of these are initialized data in DGROUP. No write to any of them exists in the lifted code: the cross-reference finds only reads. So a host hook can overwrite them once after start, the same way economy.c patches VARS.

### 2a. Species table: ds:0x453A, 20 entries x 0x1A bytes; count word ds:0x4742 = 20

| field | readers | meaning |
|---|---|---|
| +0x00 far ptr | fn_13E5D, fn_1D253, fn_24646, fn_24ECF, fn_28063, fn_2873B, fn_2C621, fn_2C849, fn_2CA76, fn_2CD45, fn_2D380 | species name (ds:0x5506...) **traced** |
| +0x04 far ptr | not found as a direct operand | 13C5:xxxx for 19 species, 0 for Vegasaurus. Not traced |
| +0x08, +0x0A | not found as direct operands | signed values (-60..5, -5..27). Not traced; may be read through a pointer |
| +0x0C | - | 1 for every species. Not traced |
| +0x0E | fn_13F47 (copied into the new dino instance at +0x20/+0x22) | 1..6. Meaning not traced |
| +0x10 | fn_2C335, fn_2DC93, fn_20345 | food per period (inferred: sauropods are 20 and 27, small species 1-2; read by feeding) |
| +0x12 | fn_2C335, fn_2DB46, fn_2DC93, fn_20345 | diet: 0 = meat, 1 = plants (inferred: 0 for exactly the carnivores plus Vegasaurus) |
| +0x14 | fn_2B10F (VARS 11-13 bonus), fn_2DB46 (bigger eats smaller) | size class 0..2 (**traced** compare in fn_2DB46; 'size' inferred, see the SIZES screen strings at ds:0x6A0A) |
| +0x16 int32 | fn_25216 (buy), fn_248B2 / fn_2508C / fn_251CE (refund/sell), fn_2873B (auction opening bid), fn_27B6F (auction proceeds), fn_2CD45 (rustlers), fn_2DC93, fn_2E46F (park value) | **price in dollars** (traced into cash) |

| i | species | +8 | +A | +C | +E | +10 food | +12 diet | +14 size | +16 price |
|---|---|---|---|---|---|---|---|---|---|
| 0 | Albertosaurus | -40 | 0 | 1 | 4 | 2 | 0 | 1 | 3400 |
| 1 | Allosaurus | 5 | 25 | 1 | 4 | 2 | 0 | 1 | 4250 |
| 2 | Ankylosaurus | -35 | 15 | 1 | 4 | 3 | 1 | 1 | 5750 |
| 3 | Apatosaurus | 0 | 0 | 1 | 2 | 20 | 1 | 2 | 8750 |
| 4 | Coelophysis | -25 | 0 | 1 | 1 | 1 | 0 | 0 | 1250 |
| 5 | Corythosaurus | -30 | 0 | 1 | 1 | 3 | 1 | 1 | 7250 |
| 6 | Deinonychus | -20 | 10 | 1 | 4 | 1 | 0 | 0 | 1250 |
| 7 | Diplodocus | -60 | 27 | 1 | 6 | 27 | 1 | 2 | 9250 |
| 8 | Edmontosaurus | -40 | 10 | 1 | 4 | 4 | 1 | 1 | 6000 |
| 9 | Hadrosaurus | -20 | 10 | 1 | 4 | 2 | 1 | 1 | 3500 |
| 10 | Hypsilophodon | -10 | -5 | 1 | 1 | 1 | 1 | 0 | 1500 |
| 11 | Iguanodon | -40 | 15 | 1 | 4 | 5 | 1 | 2 | 8500 |
| 12 | Ornithomimus | -26 | 8 | 1 | 2 | 2 | 1 | 0 | 1250 |
| 13 | Panaplosaurus | -40 | 3 | 1 | 4 | 3 | 1 | 1 | 3250 |
| 14 | Pentaceratops | -10 | 3 | 1 | 4 | 3 | 1 | 2 | 1750 |
| 15 | Saurolophus | -30 | 0 | 1 | 4 | 4 | 1 | 2 | 5500 |
| 16 | Stegosaurus | 0 | 20 | 1 | 4 | 2 | 1 | 1 | 3250 |
| 17 | Triceratops | 0 | 7 | 1 | 4 | 6 | 1 | 2 | 7500 |
| 18 | Tyrannosaurus | 0 | 20 | 1 | 4 | 7 | 0 | 2 | 9750 |
| 19 | Vegasaurus | 0 | 0 | 1 | 1 | 7 | 0 | 0 | 25000 |

fn_13F47 picks a random species with rand % ds:0x4742, so Vegasaurus (index 19) can be drawn there. That function's callers are not traced.

### 2b. Price and wage tables

| Location | Format | Values | Readers | Meaning |
|---|---|---|---|---|
| ds:0x5A3E | int16[3], index land (ds:0x6FAE or the selection ds:0xBA96) | 500, 1000, 750 | fn_1DBE5, fn_1DD42, fn_1DFF3, fn_2DC93, fn_2E46F | **price of one pen** per land type (traced into cash; string 44 "not enough money to buy a pen") |
| ds:0x5EB9 | int16[3][3], index page*3 + item (ds:0x5EE1, ds:0x5EDF) | meats 25, 75, 100; plants 12, 18, 25; seeds 1, 5, 9 | fn_1F6A5, fn_1F773 | **food prices** (x amount, into cash). Page order from strings 64-66 (meats, plants, seeds): inferred |
| ds:0x5D49 | struct[6] stride 0x36; +0 int16 wage, +2 far ptr name | maintenance 1400, veterinarian 1800, security guard 1250, tour guide 900, concessions operator 1100, manager 2400 | wage: fn_2B864 (payroll, divided through fn_0172F), fn_2DC93 (count x wage, halved), fn_1E74D, fn_1E948, fn_1ECE4, fn_1F1E2, fn_2220C | **staff wages** (names at +2 traced: ds:0x608D..0x60DC). The period each wage covers is not traced |
| ds:0x6875 | int16[4], index ds:0x6860 | 5000, 1000, 7500, 10000 | fn_23B05, fn_236F5, fn_243AE, fn_2DC93, fn_2E46F; [3] also fn_2C849/fn_2CA76 | **building prices** (inferred). Index 3 matches the parking lots count ds:0x6FAC = ds:0x6FA6[3], and VARS 88 repaving is 10000 per lot. Indexes 0-2 are not identified (food stands / gift shops are likely, from strings 78/81) |
| ds:0x687D | int16[3], index ds:0x6862 | 1000, 2500, 5000 | fn_23B05, fn_236F5, fn_243AE | **fence prices** per pen (inferred: strings 97, 102) |
| ds:0x6883 | int16 | 1000 | fn_23B05 | **electrify a pen** (inferred: string 101, read on its own) |
| ds:0x6885 | int32[4], index ds:0x6864 | 750, 2500, 10000, 50000 | fn_23B05 (adds into the per-month expense ledger ds:0xC12B), fn_236F5, fn_243AE | **advertising prices** per quarter (inferred: string 96; 4 slots like VARS 4-7) |
| ds:0x6895 / ds:0x689D | int16[4] flags | 0 | fn_2366D, fn_23B05 (write); fn_2D817 copies ds:0x689D into the active flags ds:0xBF4E | ads bought for next quarter, and active ads (inferred) |

### 2c. State globals that balance code reads (not tunables)

| ds: | Meaning | Confidence |
|---|---|---|
| 0xBAD4 (int32) | working cash. Shops spend from it; fn_1B793 / fn_1CE0B / fn_1D0A0 reset it from 0x5C3A | traced (writers listed in ledger rows) |
| 0x5C3A (int32) | committed cash / bank balance; the high score (fn_1834F) and the tax base use it | traced reads; 'score' inferred |
| 0xBFBB (int32) | loan balance | traced (bank strings 130-134) |
| 0xBFCB (int32[4]) | admission price per quarter, cents | traced |
| 0xBF56 (int32) | this quarter's admission, copied from 0xBFCB[ds:0xCCFA] | traced |
| 0xBFDF (int32) | visitors today | traced (string 76) |
| 0x6FB2 (int32) | visitors accumulated | traced add |
| 0x6F88..0x6F92 (int16[6]) | staff counts: maintenance, vet, security, tour guide, concessions, manager | order inferred from strings 50-55 and the checks above |
| 0x6F94 (int16[9]) | food stock and related counts (string 83 "units of meat and units of plants") | inferred |
| 0x6FA6 (int16[4]) | building counts; [3] = parking lots 0x6FAC | inferred |
| 0x6FAE | land type of the park, 0..2 (-1 at new game) | traced index |
| 0x6FC0 (int32) | hunger counter written by feeding, read by attendance | inferred |
| 0x6FC4 (int32) | committed cash at the start of the tax year | traced |
| 0x4384 + pen x 0x14 | pen table (10 pens): +0 ?, +0xE species (-1 none), +0x10 dino count | traced shape |
| 0xCCFA / 0xCCFC / 0xCCFE | quarter / year / month | traced |

## 3. Balance functions

65 functions are flagged. 64 are still `lifted` (fn_1D0A0 was named `save_period_snapshot` while this survey was written), and 20 of the 65 are in the widescreen slices. Categories: E economy/prices/bank, V visitors/admission/concessions, D dinos, S staff, R random events, T simulation step/data load, W win/lose/score. The full list with evidence is in `tools/ledger/balance.csv`.

### Top 10 (`bal_rank`)

| rank | function | cat | why |
|---|---|---|---|
| 1 | fn_2B10F | VE | All of attendance and admission revenue: 43 VARS slots (2-41, 84, 85, 90). The single biggest balance lever |
| 2 | fn_2DC93 | TEDS | The simulation step: monthly bills, loan payment, foreclosure, and the caller of everything below |
| 3 | fn_28FF0 | T | VARS.DAT loader. Naming the buffer makes every VARS read readable (already in a widescreen slice) |
| 4 | fn_290BC | TE | New-game init: starting cash, loan and admission (already in a widescreen slice) |
| 5 | fn_2BB56 | VE | Concession revenue (VARS 42-67, 81; least decoded) |
| 6 | fn_2B864 | SE | Payroll; staff quit when unpaid |
| 7 | fn_2D817 | TSE | Quarter end: managers, ads, births and year-end calls |
| 8 | fn_2CD45 | RE | Disasters and fees |
| 9 | fn_2D380 | D | Escapes |
| 10 | fn_2C335 | D | Feeding and hunger |

Others by area:
- Bank: fn_25852, fn_2597F, fn_25E11, fn_25C25, fn_2E3ED, fn_25AAD, fn_25B79.
- Purchases: land fn_1DBE5, fn_1DD42, fn_1DFF3; store fn_23B05, fn_236F5, fn_243AE, fn_2366D; food fn_1F6A5, fn_1F773; dinos fn_25216, fn_248B2, fn_2508C, fn_251CE; cart fn_1D253, fn_1D5B1, fn_1D600, fn_1B793, fn_1CE0B, fn_1D0A0; plus fn_205B0 (adds $1 on a counter; role not decoded).
- Staff: fn_1E74D, fn_1E948, fn_1ECE4, fn_1F1E2, fn_2220C, fn_1E5D8, fn_1EFD9.
- Auction: fn_2873B, fn_27ECA, fn_28063, fn_27B6F, fn_28A6E, fn_28DF1.
- Dinos: fn_2C621, fn_2DB46, fn_2D269, fn_13F47, fn_20345, fn_24ECF.
- Events: fn_2C849, fn_2CA76.
- Visitors/UI: fn_2C1BE, fn_2BAE7, fn_2197A, fn_22A6D.
- Win/lose: fn_2E46F (sell park), fn_1834F, fn_184C6 (high score).

Win/lose: the only loss found is foreclosure, when the loan payment can't be made (string 152, fn_2DC93). The game ends by choice with "sell your park" (string 116, fn_2E46F adds land, building and dino values to committed cash). The score is then compared with TOPTEN.DAT (fn_1834F, string 151). No win condition was found.

## 4. Quick wins (tunable without decompiling much)

Each of these is plain data. A port hook can rewrite it after load and behind the Options economy switch, the way `economy.c` does. The file on disk stays original.

1. **VARS.DAT, any of the 87 read slots.** The hook already exists (`economy_loaded`). Adding entries to its `k_fix` table is enough for starting cash/loan (0, 83), admission (1), ticket bands (17-24), seasons (25-36), parking capacity (37, 38), staff ratios (39, 84, 85), hunger penalty (41), birth/death/escape chances (72, 74-77, 82), events (86-89), tax (79), loan payment (80) and the first-year boost (90). Mind that vars 0 and 83 together set the bank offer (fn_25852), as economy.c notes.
2. **Species table ds:0x453A**: price (+0x16), food (+0x10), size (+0x14). A new hook after DGROUP is initialized can write these. There is no writer in the game code to fight with.
3. **Pen price per land, ds:0x5A3E** (3 words).
4. **Food prices, ds:0x5EB9** (9 words).
5. **Staff wages, ds:0x5D49 + i x 0x36** (6 words).
6. **Store prices**: buildings ds:0x6875 (4 words), fences ds:0x687D (3 words), electricity ds:0x6883, advertising ds:0x6885 (4 dwords).

Not quick (need the function cleaned first): the year-0 bump (<= 80 gets +20) and the -10 steps in fn_2B10F; the /7 and cap 5 in the hunger penalty; /12 in fn_2D380; the 90% auction payout (fn_28063) and 5% step (fn_27ECA); the month-6 license test (fn_2CD45); every `rand % 100` roll.

Before relying on the inferred meanings in 2b, a tester should change one value and watch the matching screen (store, Dino Diner, staff office). That check is cheap and was not done here (headless runs aren't deterministic yet).

## 5. Recommended work order

1. Finish the widescreen slices (`ws-slices.csv`). 20 balance functions are in them already, including the VARS loader fn_28FF0 and the new-game init fn_290BC.
2. Then the balance slices, frozen in `/workspace/dino-park-tycoon/balance-slices.csv`: 45 lifted balance functions not in a widescreen slice, sorted by `bal_rank` then ledger `order`, dealt round-robin into 4 slices. Ranked functions come first even when they are deep. For example fn_2DC93 is at depth 20, so take it with its callees left as shims, as the playbook allows for the widescreen top 10.
3. While cleaning a balance function, give each VARS read a name: an index enum in a header (for example `VAR_TICKET_BAND1_LIMIT = 17`) next to a `vars_get(i)` accessor over ds:0xBFC7. That is the step that turns this survey into tunables. Keep economy.c working (its slot numbers are the same indexes).
4. Add the confirmed globals from section 2c to GLOBALS.md as each function is cleaned (traced ones to dgroup.h).
5. Balance changes themselves are separate PRs behind the Options economy switch (todo.md: "Tighten the economy"), not part of a cleanup PR.

## Open questions

1. **Ticket price above VARS 23 ($9.75):** no band matches, and fn_2B10F multiplies by the uninitialized local `ss:[bp-8]` (as lifted). What does the original do at those prices? Is it an original bug?
2. **VARS 11-13 index:** fn_2B10F loops over pens but indexes the species table with the pen index (`si * 0x1A + 0x454E`), not the pen's species at ds:0x4392. Original bug, or a misread? Check it against Ghidra and a run.
3. VARS 42-67 and 81 (concessions): the arithmetic is collected but the roles are not decoded. What are ds:0x6F94, ds:0x6F9A and ds:0x6FA0 exactly?
4. VARS 68-71 (25, 25, 50, 100): no reader found. Are they dead, or reached by an index the scan missed?
5. Species fields +0x08, +0x0A, +0x0C and the far pointer +0x04: no direct reader. They may be read through a computed pointer (fn_2220C and fn_2DB46 build `&species[i]` in a local).
6. Building indexes 0-2 at ds:0x6875 (5000, 1000, 7500): which buildings are they?
7. Wage period: is the wage table monthly? fn_2B864 divides it, and fn_2DC93 uses count x wage / 2.
8. When does fn_0B73A call fn_2DC93 and fn_2D817 (per game day, per screen change)? This sets how often every rate above applies.
9. ds:0xBF63 (doubled when cash >= VARS 86, read by the event and vandal code) and ds:0xBFBF (visitors / VARS 2, capped at 32) are not traced.
10. VARS 40 and 78 (staff ratios in the office report): exact formulas not read.

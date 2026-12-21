# fn_2B10F — update_attendance_and_admission (inferred)

Linear address 0x2B10F. Far, entry 28FF:211F. No arguments. Frame of 0x14 bytes. SI and DI saved. Daily attendance and admission revenue (balance survey rank 1).

## Behavior

- Day factor = vars+8 + rand % (2 * vars+0xC + 1) - vars+0xC; admission ds:0xBF56 = quarter table ds:0xBFCB[ds:QUARTER].
- Count dinosaurs per species over the 10 pens.
- Visitors ds:0xBFDF start at vars+0x20; add visitors * bonus / 100 for each species present (vars+0x24), each species with more than one dinosaur (vars+0x28) and each occupied pen (species rating). Visitors == 100 becomes 0.
- Capacity = parking lots ? vars+0x98 * lots : vars+0x94; visitors capped at capacity * day factor.
- Multiply by (10000 + active ad slots) / 10000, average pen rating / 100, and the admission price bracket factor / 100.
- Land type set: weather factor (first year and <= 80: +10), visitors * weather / 100; otherwise visitors = 0. Visitors /= 100.
- Security: visitors > guards * vars+0x9C subtracts 10 from the factor. No tour guides: factor -= vars+0x150; otherwise factor += min(guides - 1, rated pens) * vars+0x154. Visitors *= factor / 100.
- Hunger: visitors *= (100 - vars+0xA4 * min(hunger / 7, 5)) / 100.
- No staff at all, or event timer set with event flag clear: visitors = 0. First year: visitors *= vars+0x168 / 100.
- ds:0xBFBF = visitors / max(vars+8, 1), capped at 0x20.
- Visitors total ds:0x6FB2 += visitors; admission * visitors / 100 added to working cash and committed cash.

## Test

src/recomp/fn_2B10F_test.c, 4000 cases. The stack is pinned at 8000:F000 so it cannot overlap DGROUP; callees are recording stubs. Full CPU (including flags), full memory image and event logs compared against a verbatim lifted copy.

## Deviations from original

None.

## Name

update_attendance_and_admission, inferred from behavior. fn_2B10F stays as a one-line shim. Cleaned body in src/recomp/update_attendance_and_admission.c.

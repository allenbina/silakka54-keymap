# silakka54-keymap

Vial configuration for my Silakka54 (split 54-key) keyboard. Tracked in git so tuning steps are reversible and intentional.

## Layouts

- `layouts/baseline.vil` — what I'm currently running. QWERTY, no home row mods (HRMs pulled after false-positive issues). Kept as a reference/rollback.
- `layouts/v1-hrm.vil` — same layout, but the 8 home row alphas use proper `MT()` mod-taps (GACS: GUI/Alt/Shift/Ctrl from pinky→index, mirrored). This is the version being tested.

Only those 8 keys differ between the two files. Thumbs, combos, tap dances, macros, layers, and settings are byte-identical.

## Home row in `v1-hrm.vil`

| Finger  | Left              | Right                   |
|---------|-------------------|-------------------------|
| Pinky   | `LGUI_T(KC_A)`    | `LGUI_T(KC_SCOLON)`     |
| Ring    | `LALT_T(KC_S)`    | `LALT_T(KC_L)`          |
| Middle  | `LSFT_T(KC_D)`    | `LSFT_T(KC_K)`          |
| Index   | `LCTL_T(KC_F)`    | `LCTL_T(KC_J)`          |

`LALT_T` on the right (not `RALT_T`) — on Windows, RAlt is AltGr and behaves differently.

## Load into Vial

1. Open Vial, connect the keyboard.
2. File → Load saved layout → pick `layouts/v1-hrm.vil`.
3. Save (writes to the keyboard's EEPROM — no firmware flash needed for keymap changes).
4. Open Settings → Tap-Hold and apply the values in `TUNING.md`.

## Workflow

```bash
# After tuning in Vial and saving the .vil back over the file:
git diff layouts/v1-hrm.vil
# Append a note to CHANGELOG.md, then:
git add layouts/v1-hrm.vil CHANGELOG.md TUNING.md
git commit -m "tune: <what and why>"
git push
```

The `.vil` is minified JSON on one line, so diffs look huge. If it gets in the way, a pre-commit pretty-printer is described in `TUNING.md`.

## Flashing vs. keymap saves

Most things we'll iterate on (keymap, combos, tap dances, tap-hold settings exposed in Vial's UI) do **not** require firmware flashing — Vial writes them to EEPROM over USB. Firmware flashing is only needed for per-key `get_tapping_term()` overrides or other C-level QMK changes. See `TUNING.md` for when that line gets crossed.

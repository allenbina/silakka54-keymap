# CLAUDE.md — silakka54-keymap

Context for Claude Code sessions in this repo.

## Current layout (since 2026-12-23)

- Source of truth: `firmware/keymaps/corne/keymap.c`, mirroring the Corne (`corne-j-keyboard-zmk`). It is custom firmware, so the `.vil` files and the notes about them below are history for the stock firmware.
- Typing behaviour code is shared with `dactyl_manuform`. A fix in one probably belongs in the other.
- `RALT_T(KC_L)` is on purpose, to match the Corne.
- Build with `tools/build.sh`, redraw with `tools/draw.py`, flash as described in `README.md`.
- One UF2 per half (`EE_HANDS`). Never flash the left file on the right half or the other way round.
- `default_combos` in `keymap.c` is only written when Vial's combo storage is empty (after a new build is flashed).

## What this repo is

Vial configuration for a **Silakka54** split keyboard (wired USB, running Vial-QMK firmware). This tracks the `.vil` files so keymap changes are reversible.

## Layouts

- `layouts/baseline.vil` — last known-working QWERTY layout, **no HRMs** (pulled after false-positive issues with tap dances on the home row). Rollback target.
- `layouts/v1-hrm.vil` — baseline + proper `MT()` mod-taps on the 8 home row alphas (GACS: GUI/Alt/Shift/Ctrl, pinky→index). This is what's being tuned.

Only the 8 home-row keys differ between the two files.

## Key facts

- **.vil files are JSON.** Read them directly — don't treat them as opaque.
- **Vial saves keymap/combos/tap-dances to EEPROM over USB** — no firmware flash needed for those changes. User just loads the `.vil` in Vial and clicks Save.
- **Firmware flashing** is only required for C-level things Vial doesn't expose (per-key `get_tapping_term`, `CHORDAL_HOLD`, etc.). That needs the keyboard in bootloader mode — a physical reset-button press or a `QK_BOOT`-bound keycombo. Claude can't trigger that remotely.
- **Windows host.** Use `LALT_T` not `RALT_T` on the right hand — RAlt is AltGr on Windows.

## Conventions

- Don't modify `baseline.vil` except to replace it with a new known-good export. It's the rollback.
- All tuning goes in `v1-hrm.vil` (or future `v2-*.vil` variants if we branch).
- When the user reports a misfire, append an issues-log entry to `CHANGELOG.md` with exact keypress sequence, finger/side, and current settings — **before** proposing a fix.
- Chase root causes over symptom patches. If a pinky is false-firing, raise the pinky term (or go per-key in firmware) — don't reach for Quick Tap Term as a hack.
- The dead `TD(1)`–`TD(8)` definitions in the `.vil` are intentional ballast (rollback hatch). Don't clean them up unprompted.

## When editing the .vil programmatically

- It's minified JSON on a single line. Use string replacement for surgical edits or `json.loads`/`json.dumps` for bigger rewrites.
- Validate with `json.loads(pathlib.Path(p).read_text())` before committing.
- Verify the intended key count changed and nothing else:
  ```bash
  git diff layouts/v1-hrm.vil  # should be small and surgical
  ```

## User profile

- Intermediate-strong keyboardist, already tried and retreated from tap-dance HRMs. Wants the real MT() treatment with proper tap-hold settings, not another band-aid.
- Day job: data platform engineering (Informatica, Databricks). Fluent in config-as-code and CI patterns — frame things that way.
- Prefers root-cause fixes over workarounds.

## Useful commands

```bash
# Pretty-print a .vil for human reading (doesn't overwrite):
py -c "import json,pathlib,sys; print(json.dumps(json.loads(pathlib.Path(sys.argv[1]).read_text()), indent=2))" layouts/v1-hrm.vil

# Diff two layouts structurally (field-by-field):
py -c "import json,pathlib,sys; a=json.loads(pathlib.Path(sys.argv[1]).read_text()); b=json.loads(pathlib.Path(sys.argv[2]).read_text()); [print(k, a[k]==b[k]) for k in a]" layouts/baseline.vil layouts/v1-hrm.vil
```

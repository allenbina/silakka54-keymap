# Changelog

## Corne layout, custom firmware (2026-12-23)

- New Vial-QMK keymap in `firmware/keymaps/corne/`, mirroring the Corne with a number row and changed outer columns.
- 5 layers instead of the stock 4. Home row mods use the Corne's timing, ported in `dactyl_manuform`.
- USB works on either half (`EE_HANDS`, one UF2 per side).
- README pictures drawn from `keymap.c` by `tools/draw.py`.

## v1-hrm — initial (2026-04-23)

- Baseline copied from live Vial export (QWERTY, TD(0) pinky shift, thumb cluster unchanged).
- Home row alphas swapped from plain keycodes to `MT()` mod-taps (GACS pattern, pinky→index).
  - Left: `A=LGUI`, `S=LALT`, `D=LSFT`, `F=LCTL`
  - Right: `;=LGUI`, `L=LALT`, `K=LSFT`, `J=LCTL`
- Everything else (combos, tap dances, macros, layers, settings) identical to baseline.
- Dead `TD(1)`–`TD(8)` definitions left in place as rollback hatch — harmless, not referenced anywhere.

## Issues log

_Add entries here as misfires show up. Format:_

```
YYYY-MM-DD — <symptom> while typing <context>. TT=<current>. Fix: <what changed>.
```

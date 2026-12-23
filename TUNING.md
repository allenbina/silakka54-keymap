> For the stock firmware with `layouts/*.vil`. The current firmware has its home row settings in
> `firmware/keymaps/corne/config.h` and `keymap.c`; see `README.md`.

# HRM tuning guide

## First-load settings (Vial → Settings → Tap-Hold)

Start here, then adjust based on the issues log below.

| Setting                     | Value | Rationale                                                        |
|-----------------------------|-------|------------------------------------------------------------------|
| Tapping Term                | 185   | Baseline compromise — pinkies want higher, index wants lower.    |
| Permissive Hold             | On    | Nested keypress resolves as hold — major accuracy win for HRMs.  |
| Hold On Other Key Press     | On    | Any other key while a mod-tap is held → hold immediately.        |
| Ignore Mod Tap Interrupt    | On    | Don't treat rollover as "tap the mod" — resolves as hold.        |
| Quick Tap Term              | 0     | A recent tap shouldn't short-circuit a subsequent hold.          |
| Tapping Term (in Vial file) | 175   | Current `settings.4` value; UI setting above overrides per run.  |

Vial does not expose per-key tapping term in the GUI on stock firmware. If pinky false-positives persist after tuning, see "Going to firmware" below.

## Adaptation — first week

HRMs feel bad for the first 2–5 days, then click. Don't chase settings in the first 48 hours — you're retraining muscle memory, not the keyboard.

Touch-type drills that stress HRMs:
- `as`, `sa`, `df`, `fd`, `jk`, `kj`, `lk`, `kl` — fast rollovers that shouldn't trigger mods.
- `a` + space, `s` + space, etc. — a quick tap with a following key should still type the letter.
- Hold `d` (shift) then `t` → `T`. Hold `f` (ctrl) then `c` → Ctrl+C. These must feel instant.

## Issues log template

Append to `CHANGELOG.md` when something misfires. Include:

- Exact keypress sequence (e.g. "typing `the` — got `Tab he` instead").
- Which finger/side.
- Whether it was under time pressure or relaxed typing.
- Current Tapping Term and Permissive Hold state.

Patterns to watch for:

| Symptom                                                | Likely cause                  | Fix                                        |
|--------------------------------------------------------|-------------------------------|--------------------------------------------|
| Pinky letters (`a`, `;`) firing as GUI/super           | Tapping term too short        | Raise TT to 195–200                        |
| `the`, `and`, `for` fast-types triggering Ctrl/Shift   | Missing Permissive Hold       | Turn on Permissive Hold                    |
| Shift not registering on quick Shift+letter            | Quick Tap Term eating hold    | Quick Tap Term → 0                         |
| Index finger (F, J) too twitchy                        | Index needs lower TT          | Firmware: per-key get_tapping_term         |
| HRM fires on same-hand combos                          | Needs Chordal Hold            | Firmware: enable CHORDAL_HOLD              |

## Going to firmware (per-key tapping term)

If global tuning isn't enough, the next step is a Vial-QMK fork with `TAPPING_TERM_PER_KEY`:

```c
uint16_t get_tapping_term(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case LGUI_T(KC_A):
        case LGUI_T(KC_SCOLON):
            return 210;  // pinky slowest
        case LALT_T(KC_S):
        case LALT_T(KC_L):
            return 195;  // ring
        case LSFT_T(KC_D):
        case LSFT_T(KC_K):
            return 180;  // middle
        case LCTL_T(KC_F):
        case LCTL_T(KC_J):
            return 170;  // index fastest
        default:
            return TAPPING_TERM;
    }
}
```

Add the Vial-QMK fork as a git submodule (not a copy) so upstream updates stay easy:

```bash
git submodule add https://github.com/vial-kb/vial-qmk.git firmware/vial-qmk
```

## Pretty-printing the .vil on commit

The `.vil` is minified JSON — diffs are a wall of text. Optional pre-commit hook:

```bash
# .git/hooks/pre-commit
#!/bin/sh
for f in layouts/*.vil; do
  if git diff --cached --name-only | grep -q "$f"; then
    py -c "import json,sys,pathlib; p=pathlib.Path('$f'); d=json.loads(p.read_text()); p.write_text(json.dumps(d, indent=2))"
    git add "$f"
  fi
done
```

Make it executable: `chmod +x .git/hooks/pre-commit`. Vial reads both minified and pretty-printed fine.

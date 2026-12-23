r"""Draw the README pictures from firmware/keymaps/corne/keymap.c.

Usage: .venv\Scripts\python tools\draw.py
Setup: py -m venv .venv && .venv\Scripts\pip install -r requirements.txt
"""
import json
import re
import subprocess
import sys
from pathlib import Path

import yaml

ROOT = Path(__file__).resolve().parent.parent
FW = ROOT / "firmware/keymaps/corne"
OUT = ROOT / "keymap-drawer"

NAMES = {"_BASE": "QWERTY", "_SYM": "num", "_MOUSE": "mouse", "_NAV": "arrows", "_NUM": "numpad"}


def mdi(name):
    return f"$$mdi:{name}$$"


SHIFTED = {
    "GRV": "`~", "MINS": "-_", "EQL": "=+", "BSLS": "\\|", "SCLN": ";:", "QUOT": "'\"",
    "COMM": ",<", "DOT": ".>", "SLSH": "/?", "LBRC": "[{", "RBRC": "]}",
    **{n: n + s for n, s in zip("1234567890", "!@#$%^&*()")},
}
PLAIN = {
    "EXLM": "!", "AT": "@", "HASH": "#", "DLR": "$", "PERC": "%", "CIRC": "^", "AMPR": "&",
    "ASTR": "*", "LPRN": "(", "RPRN": ")", "PLUS": "+", "LCBR": "{", "RCBR": "}", "PIPE": "|",
    "ESC": mdi("keyboard-esc"), "TAB": mdi("keyboard-tab"), "ENT": mdi("keyboard-return"),
    "SPC": mdi("keyboard-space"), "BSPC": mdi("backspace"), "DEL": mdi("backspace-reverse-outline"),
    "LCTL": mdi("apple-keyboard-control"), "LALT": mdi("apple-keyboard-option"),
    "LSFT": mdi("apple-keyboard-shift"), "LGUI": "LEFT WIN",
    "UP": mdi("arrow-up-bold"), "DOWN": mdi("arrow-down-bold"),
    "LEFT": mdi("arrow-left-bold"), "RGHT": mdi("arrow-right-bold"),
    "PGUP": "PG UP", "PGDN": "PG DN", "PSCR": "PRINT SCREEN", "SCRL": "SCROLL LOCK", "PAUS": "PAUSE BREAK",
    "BRIU": mdi("brightness-7"), "BRID": mdi("brightness-5"),
    "VOLU": mdi("volume-high"), "VOLD": mdi("volume-low"), "MUTE": mdi("volume-off"),
}
OTHER = {
    "_______": {"t": mdi("transfer"), "type": "trans"},
    "MS_BTN1": mdi("mouse-left-click-outline"),
    "MS_BTN2": mdi("mouse-right-click-outline"),
    "MS_BTN3": mdi("mouse-scroll-wheel"),
    **{f"MS_{d}": {"t": mdi(f"menu-{i}"), "s": mdi("mouse")}
       for d, i in (("UP", "up"), ("DOWN", "down"), ("LEFT", "left"), ("RGHT", "right"))},
    "QK_BOOT": mdi("progress-download"),
    "QK_RBT": {"t": mdi("backup-restore"), "type": "bootloader"},
    "CW_TOGG": mdi("alpha-w-box"),
    "SFT_CAPS": "Sft/ Caps",
}
MODS = {
    "GUI": mdi("apple-keyboard-command"), "ALT": mdi("apple-keyboard-option"),
    "SFT": mdi("apple-keyboard-shift"), "CTL": mdi("apple-keyboard-control"),
}


# Combos that would otherwise be drawn on top of another one
PLACE = {"QK_BOOT": {"a": "top"}, "SFT_CAPS": {"a": "top"}, "KC_PSCR": {"a": "bottom"}}


def legend(key, aliases):
    key = aliases.get(key, key)
    if key in OTHER:
        return OTHER[key]
    if m := re.fullmatch(r"MO\((\w+)\)", key):
        return NAMES[m[1]]
    if m := re.fullmatch(r"LT\((\w+), (\w+)\)", key):
        return {"t": legend(m[2], aliases), "h": NAMES[m[1]]}
    if m := re.fullmatch(r"[LR](GUI|ALT|SFT|CTL)_T\((\w+)\)", key):
        inner = legend(m[2], aliases)
        return {**(inner if isinstance(inner, dict) else {"t": inner}), "h": MODS[m[1]]}
    name = key.removeprefix("KC_")
    if name in SHIFTED:
        return {"t": SHIFTED[name][0], "s": SHIFTED[name][1]}
    if name in PLAIN:
        return PLAIN[name]
    if re.fullmatch(r"[A-Z]|F\d+|HOME|END", name):
        return name
    sys.exit(f"no legend for {key}: add it to tools/draw.py")


def combo_legend(key, aliases):
    """Combos are drawn small: leave out the shifted symbol."""
    k = legend(key, aliases)
    return k["t"] if isinstance(k, dict) and "s" in k else k


def split_keys(text):
    return [k.strip() for k in re.split(r",(?![^(]*\))", text) if k.strip()]


def physical_layout():
    """Key positions from vial.json, in the order LAYOUT() lists the keys."""
    pos, y = {}, 0
    for row in json.loads((FW / "vial.json").read_text())["layouts"]["keymap"]:
        x = 0
        for item in row:
            if isinstance(item, dict):
                x += item.get("x", 0)
                y += item.get("y", 0)
            else:
                pos[item] = {"x": x, "y": y}
                x += 1
        y += 1
    order = [f"{r + h},{c}" for r in range(4) for h, cols in ((0, range(6)), (5, range(5, -1, -1))) for c in cols]
    order += ["4,3", "4,4", "4,5", "9,5", "9,4", "9,3"]
    assert sorted(order) == sorted(pos)
    top = min(p["y"] for p in pos.values())
    return [{"x": pos[k]["x"], "y": pos[k]["y"] - top} for k in order]


def main():
    src = (FW / "keymap.c").read_text(encoding="utf-8")
    aliases = dict(re.findall(r"#define (\w+) (\w+\(.*\))", src))
    raw = {m[1]: split_keys(m[2]) for m in re.finditer(r"\[(_\w+)\] = LAYOUT\((.*?)\n    \)", src, re.S)}
    layers = {n: [legend(k, aliases) for k in keys] for n, keys in raw.items()}

    base = raw["_BASE"]
    for i, key in enumerate(base):  # mark the thumb key that is held to reach each layer
        if m := re.match(r"(?:LT|MO)\((\w+)", aliases.get(key, key)):
            layers[m[1]][i] = {"type": "held"}

    block = re.search(r"default_combos\[\] = \{(.*?)\n\};", src, re.S)[1]
    combos = [
        {"p": [base.index(k) for k in split_keys(keys)], "k": combo_legend(out, aliases), "l": [NAMES["_BASE"]], **PLACE.get(out, {})}
        for keys, out in re.findall(r"\{\{(.*?)\}, (\w+)\}", block)
    ]

    OUT.mkdir(exist_ok=True)
    info = OUT / "silakka54.json"
    info.write_text(json.dumps({"layouts": {"LAYOUT": {"layout": physical_layout()}}}, indent=1) + "\n")
    data = {"layers": {NAMES[n]: keys for n, keys in layers.items()}, "combos": combos}
    (OUT / "silakka54.yaml").write_text(yaml.safe_dump(data, sort_keys=False, allow_unicode=True), encoding="utf-8")
    svg = subprocess.run(
        [sys.executable, "-X", "utf8", "-m", "keymap_drawer", "-c", ROOT / "keymap_drawer.config.yaml",
         "draw", "-j", info, OUT / "silakka54.yaml"],
        check=True, capture_output=True, encoding="utf-8",
    ).stdout
    (OUT / "silakka54.svg").write_text(svg, encoding="utf-8")
    print(f"{len(layers)} layers, {len(combos)} combos -> {OUT / 'silakka54.svg'}")


if __name__ == "__main__":
    main()

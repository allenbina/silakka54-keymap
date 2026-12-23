// SPDX-License-Identifier: GPL-2.0-or-later
// Silakka54 — Vial keymap, mirroring the user's Corne
// (ZMK config: corne-j-keyboard-zmk/config/eyelash_corne.keymap).
// Typing behaviour is shared with dactyl_manuform. tools/draw.py reads the layers and
// combos below to make the pictures in the README.

#include QMK_KEYBOARD_H
#include "dynamic_keymap.h"
#include "vial.h"

enum layers { _BASE = 0, _SYM, _MOUSE, _NAV, _NUM };

// Home row mods
#define HM_A LGUI_T(KC_A)
#define HM_S LALT_T(KC_S)
#define HM_D LSFT_T(KC_D)
#define HM_F RCTL_T(KC_F)
#define HM_J RCTL_T(KC_J)
#define HM_K RSFT_T(KC_K)
#define HM_L RALT_T(KC_L)
#define HM_SCLN RGUI_T(KC_SCLN)
// Thumbs
#define TH_ENT LT(_NUM, KC_ENT)
#define TH_SPC LT(_SYM, KC_SPC)
#define TH_DEL LT(_MOUSE, KC_DEL)
// Hold = Shift, double tap = Caps Lock
#define SFT_CAPS QK_KB_0

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        KC_ESC,   KC_1,     KC_2,     KC_3,     KC_4,     KC_5,        KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_MINS,
        KC_TAB,   KC_Q,     KC_W,     KC_E,     KC_R,     KC_T,        KC_Y,     KC_U,     KC_I,     KC_O,     KC_P,     KC_BSLS,
        KC_GRV,   HM_A,     HM_S,     HM_D,     HM_F,     KC_G,        KC_H,     HM_J,     HM_K,     HM_L,     HM_SCLN,  KC_QUOT,
        KC_LCTL,  KC_Z,     KC_X,     KC_C,     KC_V,     KC_B,        KC_N,     KC_M,     KC_COMM,  KC_DOT,   KC_SLSH,  KC_EQL,
                                      KC_LALT,  MO(_NAV), TH_ENT,      TH_SPC,   KC_BSPC,  TH_DEL
    ),

    [_SYM] = LAYOUT(
        _______,  _______,  _______,  _______,  _______,  _______,     _______,  _______,  _______,  _______,  _______,  _______,
        _______,  KC_EXLM,  KC_AT,    KC_HASH,  KC_DLR,   KC_PERC,     KC_CIRC,  KC_AMPR,  KC_ASTR,  KC_LPRN,  KC_RPRN,  KC_EQL,
        _______,  KC_1,     KC_2,     KC_3,     KC_4,     KC_5,        KC_6,     KC_7,     KC_8,     KC_9,     KC_0,     KC_GRV,
        _______,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,       KC_F6,    KC_F7,    KC_F8,    KC_F9,    KC_F10,   KC_F11,
                                      _______,  _______,  KC_SPC,      KC_ENT,   _______,  KC_F12
    ),

    [_MOUSE] = LAYOUT(
        _______,  _______,  _______,  _______,  _______,  _______,     _______,  _______,  _______,  _______,  _______,  _______,
        _______,  KC_F1,    KC_F2,    KC_F3,    KC_F4,    KC_F5,       KC_F6,    KC_F7,    MS_UP,    KC_F9,    KC_F10,   KC_F11,
        _______,  _______,  MS_BTN3,  MS_BTN2,  MS_BTN1,  _______,     _______,  MS_LEFT,  MS_DOWN,  MS_RGHT,  KC_PSCR,  KC_F12,
        _______,  QK_RBT,   _______,  QK_BOOT,  _______,  _______,     _______,  _______,  QK_BOOT,  QK_RBT,   KC_SCRL,  KC_PAUS,
                                      _______,  _______,  _______,     _______,  _______,  _______
    ),

    [_NAV] = LAYOUT(
        _______,  _______,  _______,  _______,  _______,  _______,     _______,  _______,  _______,  _______,  _______,  _______,
        KC_BRIU,  _______,  _______,  _______,  _______,  KC_VOLU,     KC_PGUP,  KC_HOME,  KC_UP,    KC_END,   KC_PGUP,  KC_EQL,
        KC_BRID,  KC_LGUI,  KC_LALT,  KC_LSFT,  KC_LCTL,  KC_VOLD,     KC_PGDN,  KC_LEFT,  KC_DOWN,  KC_RGHT,  KC_PGDN,  KC_PLUS,
        _______,  _______,  _______,  _______,  _______,  KC_MUTE,     _______,  _______,  KC_LBRC,  KC_RBRC,  _______,  _______,
                                      _______,  _______,  _______,     _______,  KC_DEL,   _______
    ),

    [_NUM] = LAYOUT(
        _______,  _______,  _______,  _______,  _______,  _______,     _______,  _______,  _______,  _______,  _______,  _______,
        _______,  _______,  _______,  KC_UP,    _______,  _______,     KC_SLSH,  KC_7,     KC_8,     KC_9,     KC_ASTR,  KC_BSPC,
        _______,  _______,  KC_LEFT,  KC_DOWN,  KC_RGHT,  _______,     KC_SLSH,  KC_4,     KC_5,     KC_6,     KC_MINS,  _______,
        _______,  _______,  _______,  KC_LSFT,  KC_LCTL,  _______,     KC_ASTR,  KC_1,     KC_2,     KC_3,     KC_PLUS,  _______,
                                      _______,  _______,  _______,     KC_ENT,   KC_0,     KC_DOT
    )
};

const char chordal_hold_layout[MATRIX_ROWS][MATRIX_COLS] PROGMEM = LAYOUT(
        'L',      'L',      'L',      'L',      'L',      'L',         'R',      'R',      'R',      'R',      'R',      'R',
        'L',      'L',      'L',      'L',      'L',      'L',         'R',      'R',      'R',      'R',      'R',      'R',
        'L',      'L',      'L',      'L',      'L',      'L',         'R',      'R',      'R',      'R',      'R',      'R',
        'L',      'L',      'L',      'L',      'L',      'L',         'R',      'R',      'R',      'R',      'R',      'R',
                                      '*',      '*',      '*',         '*',      '*',      '*'
);
// clang-format on

// ── Home row mod behaviour (same numbers as the Corne) ──────────────────────
// Tapping term 280 ms and Flow Tap 150 ms are set in config.h.

// Faster Shift on D and K only (ZMK "balanced" flavour).
bool get_permissive_hold(uint16_t keycode, keyrecord_t *record) {
    return keycode == HM_D || keycode == HM_K;
}

// Tap then hold repeats the letter: home row only.
uint16_t get_quick_tap_term(uint16_t keycode, keyrecord_t *record) {
    return IS_QK_MOD_TAP(keycode) ? 175 : 0;
}

// No home row mods in the middle of fast typing. Thumb layer keys are exempt.
uint16_t get_flow_tap_term(uint16_t keycode, keyrecord_t *record, uint16_t prev_keycode) {
    if (IS_QK_MOD_TAP(keycode) && is_flow_tap_key(keycode) && is_flow_tap_key(prev_keycode)) {
        return FLOW_TAP_TERM;
    }
    return 0;
}

// ── Combos and key override (editable in Vial; these are the defaults) ──────
// The first COMBOS_NEED_IDLE entries only fire after a 150 ms typing pause.
#define COMBOS_NEED_IDLE 9

static const vial_combo_entry_t PROGMEM default_combos[] = {
    {{KC_W, KC_E}, KC_LPRN},
    {{KC_R, KC_T}, KC_LCBR},
    {{KC_C, KC_V}, KC_LBRC},
    {{KC_I, KC_O}, KC_RPRN},
    {{KC_Y, KC_U}, KC_RCBR},
    {{KC_M, KC_COMM}, KC_RBRC},
    {{HM_SCLN, KC_QUOT}, KC_PIPE},
    {{KC_V, KC_B}, KC_LCBR},
    {{KC_N, KC_M}, KC_RCBR},
    // no idle requirement below this line
    {{TH_ENT, TH_SPC}, CW_TOGG},
    {{MO(_NAV), KC_BSPC}, KC_PSCR},
    {{KC_ESC, KC_T}, QK_BOOT},
    {{KC_LALT, TH_DEL}, SFT_CAPS},
};

static uint32_t last_press;
static bool     idle_before_chord = true;

bool pre_process_record_user(uint16_t keycode, keyrecord_t *record) {
    if (record->event.pressed) {
        uint32_t gap = timer_elapsed32(last_press);
        if (gap > COMBO_TERM) { // first key of a possible chord
            idle_before_chord = gap >= 150;
        }
        last_press = timer_read32();
    }
    return true;
}

bool combo_should_trigger(uint16_t combo_index, combo_t *combo, uint16_t keycode, keyrecord_t *record) {
    return combo_index >= COMBOS_NEED_IDLE || idle_before_chord;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    static uint32_t last_shift;
    static bool     sent_caps;
    if (keycode == SFT_CAPS) {
        if (record->event.pressed) {
            sent_caps = last_shift && timer_elapsed32(last_shift) < 300;
            if (sent_caps) {
                tap_code(KC_CAPS);
            } else {
                register_code(KC_LSFT);
            }
            last_shift = timer_read32();
        } else if (!sent_caps) {
            unregister_code(KC_LSFT);
        }
        return false;
    }
    return true;
}

// A new build wipes the stored settings; fill in the defaults when they are empty.
void keyboard_post_init_user(void) {
    vial_combo_entry_t first;
    if (dynamic_keymap_get_combo(0, &first) != 0 || first.output != KC_NO) {
        return;
    }
    for (uint8_t i = 0; i < ARRAY_SIZE(default_combos); i++) {
        vial_combo_entry_t entry;
        memcpy_P(&entry, &default_combos[i], sizeof(entry));
        dynamic_keymap_set_combo(i, &entry);
    }
    // Shift + Esc = ~
    const vial_key_override_entry_t tilde = {
        .trigger         = KC_ESC,
        .replacement     = KC_TILD,
        .layers          = 0xFFFF,
        .trigger_mods    = MOD_MASK_SHIFT,
        .suppressed_mods = MOD_MASK_SHIFT,
        .options         = vial_ko_enabled | vial_ko_option_activation_trigger_down | vial_ko_option_activation_required_mod_down | vial_ko_option_activation_negative_mod_up,
    };
    dynamic_keymap_set_key_override(0, &tilde);
    vial_init(); // reload combos and overrides
}

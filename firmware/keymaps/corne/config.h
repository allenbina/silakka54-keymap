// SPDX-License-Identifier: GPL-2.0-or-later
#pragma once

// Same UID as the stock Silakka54 Vial firmware
#define VIAL_KEYBOARD_UID {0x97, 0xD0, 0xA5, 0x97, 0x57, 0x48, 0xD0, 0x4F}

// Unlock in Vial by holding Esc + 1
#define VIAL_UNLOCK_COMBO_ROWS { 0, 0 }
#define VIAL_UNLOCK_COMBO_COLS { 0, 1 }

#define DYNAMIC_KEYMAP_LAYER_COUNT 5

// Each half stores which side it is, so USB works on either half.
// tools/build.sh makes one UF2 per side.
#define EE_HANDS

// Hold the top outer key while plugging in to reach the bootloader.
// Left uses the default matrix [0,0]; the right half needs its own position.
#define BOOTMAGIC_ROW_RIGHT 5
#define BOOTMAGIC_COLUMN_RIGHT 0

// Home row mods and combos (values from the Corne's ZMK config)
#define TAPPING_TERM 280
#define QUICK_TAP_TERM_PER_KEY
#define PERMISSIVE_HOLD_PER_KEY
#define CHORDAL_HOLD        // hold only with the other hand or a thumb
#define FLOW_TAP_TERM 150   // ZMK require-prior-idle
#define COMBO_TERM 50
#define COMBO_SHOULD_TRIGGER
#define VIAL_COMBO_ENTRIES 32

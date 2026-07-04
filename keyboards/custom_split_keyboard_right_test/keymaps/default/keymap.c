// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "keymap_german.h"
#include "sendstring_german.h"

enum layers {
    _right,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_right] = LAYOUT(
        KC_Y,   KC_U,   KC_I,     KC_O,    KC_P,    DE_UDIA,
        KC_H,   KC_J,   KC_K,     KC_L,    DE_ODIA, DE_ADIA,
        KC_B,   KC_N,   KC_M,     DE_SS,    DE_MINS, KC_DEL,

        KC_COMMA,  KC_BSPC, KC_DOT,
        KC_ENT,    KC_SPC,  KC_LSFT
    )
};

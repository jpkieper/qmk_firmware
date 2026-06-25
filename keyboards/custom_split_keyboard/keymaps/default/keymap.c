// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

enum layers {
    _lettersLeft,
    _lettersRight
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    
    [_lettersLeft] = LAYOUT(
        KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,    KC_Z,
        KC_A,    KC_S,    KC_D,    KC_F,    KC_G,    KC_H,
        KC_ESC, KC_Y,    KC_X,    KC_C,    KC_V,    KC_B,

        KC_LCTL, KC_LSFT, KC_COMMA,
        KC_ENT,  KC_SPC,  KC_DOT
    ),
    
    [_lettersRight] = LAYOUT(
        KC_NO,    DE_UE,    KC_P,    KC_O,    KC_I,    KC_U,
        KC_NO,    DE_AE,    DE_OE,   KC_L,    KC_K,    KC_J,
        KC_ESC,   KC_Y,     KC_X,    KC_B,    KC_N,    KC_M,

        KC_LCTL, KC_LSFT, KC_COMMA,
        KC_ENT,  KC_SPC,  KC_DOT
    )
};

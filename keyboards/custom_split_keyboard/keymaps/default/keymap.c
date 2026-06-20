// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /*
     * ┌───┬───┬───┬───┐
     * │ 7 │ 8 │ 9 │ / │
     * ├───┼───┼───┼───┤
     * │ 4 │ 5 │ 6 │ * │
     * ├───┼───┼───┼───┤
     * │ 1 │ 2 │ 3 │ - │
     * ├───┼───┼───┼───┤
     * │ 0 │ . │Ent│ + │
     * └───┴───┴───┴───┘
     */
    [0] = LAYOUT(
        KC_CAPS,     KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,
        KC_LSFT,     KC_A,    KC_S,    KC_D,    KC_F,    KC_G,
        KC_LCTL,     KC_Y,    KC_X,    KC_C,    KC_V,    KC_B,
                                       KC_E,    KC_COMM, KC_DOT,
                                       KC_E,    KC_ENT,  KC_SPC,
    )
};

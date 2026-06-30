// Copyright 2023 QMK
// SPDX-License-Identifier: GPL-2.0-or-later

#include QMK_KEYBOARD_H
#include "keymap_german.h"
#include "sendstring_german.h"

enum layers {
    _lettersLeft,
    _lettersRight,
    _numbers
};

enum combos {
    CMB_NUM,
    CMB_AT,
    CMB_EUR
};


const uint16_t PROGMEM num_combo[] = {KC_D, KC_F, COMBO_END};
const uint16_t PROGMEM at_combo[] = {KC_RALT, KC_1, COMBO_END};
const uint16_t PROGMEM eur_combo[] = {KC_RALT, KC_4, COMBO_END};
combo_t key_combos[] = {
    [CMB_NUM] = COMBO(num_combo, TO(_numbers)),
    [CMB_AT] = COMBO(at_combo, RALT(DE_Q)),
    [CMB_EUR] = COMBO(eur_combo, RALT(DE_E)),
};

enum {
    TD_SPC_TAB
};

void dance_space_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        tap_code(KC_SPC);
    } else {
        tap_code(KC_TAB);
    }
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_SPC_TAB] = ACTION_TAP_DANCE_FN(dance_space_finished)
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_lettersLeft] = LAYOUT(
        KC_ESC,   KC_Q,     KC_W,    KC_E,    KC_R,    KC_T,
        KC_LSFT,  KC_A,     KC_S,    KC_D,    KC_F,    KC_G,
        KC_LCTL,  KC_Z,     KC_X,    KC_C,    KC_V,    KC_B,

        KC_COMMA, KC_BSPC, KC_DOT,
        KC_ENT,   TD(TD_SPC_TAB),  TO(_lettersRight)
    ),
    [_lettersRight] = LAYOUT(
        KC_ESC,    KC_P,    KC_O,     KC_I,    KC_U,    DE_Z,
        KC_LSFT,   DE_SS,   KC_L,     KC_K,    KC_J,    KC_H,
        KC_LCTL,   DE_UDIA, DE_ODIA,  DE_ADIA, KC_M,    KC_N,
  
        KC_COMMA,  KC_BSPC, KC_DOT,
        KC_ENT,    TD(TD_SPC_TAB),  TO(_lettersLeft)
    ),
        [_numbers] = LAYOUT(
        KC_ESC,    DE_CIRC,  KC_7,     KC_8,    KC_9,    DE_PLUS,
        KC_LSFT,   DE_MINS,  KC_4,     KC_5,    KC_6,    DE_HASH,
        KC_RALT,   DE_LABK,  KC_1,     KC_2,    KC_3,    KC_0,
  
        KC_COMMA,  KC_BSPC, KC_DOT,
        KC_ENT,    TD(TD_SPC_TAB),  TO(_lettersLeft)
    )
};

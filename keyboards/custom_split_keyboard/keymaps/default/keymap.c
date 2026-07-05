#include QMK_KEYBOARD_H
#include "keymap_german.h"
#include "sendstring_german.h"

enum layers {
    _base,
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_base] = LAYOUT(
        // left half main
        KC_ESC, KC_Q, KC_W, KC_E, KC_R, KC_T,
        KC_LSFT, KC_A, KC_S, KC_D, KC_F, KC_G,
        KC_LCTL, KC_Z, KC_X, KC_C, KC_V, KC_0,

        // left thumbs
        KC_COMMA, KC_BSPC, KC_DOT,
        KC_DEL, KC_SPC, KC_ENT,

        // right half main
        KC_Y, KC_U, KC_I, KC_O, KC_P, DE_UDIA,
        KC_H, KC_J, KC_K, KC_L, DE_ODIA, DE_ADIA,
        KC_0, KC_B, KC_N, KC_M, KC_0, KC_0,

        // right thumbs
        KC_DOT, KC_BSPC, KC_COMMA,
        KC_ENT, KC_SPC, KC_LSFT
    )
};

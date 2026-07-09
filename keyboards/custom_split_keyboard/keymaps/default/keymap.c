#include QMK_KEYBOARD_H
#include "keymap_german.h"
#include "sendstring_german.h"

enum layers {
    _base,
    _num,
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
    [_base] = LAYOUT(
        // left half main
        KC_ESC, KC_Q, KC_W, KC_E, KC_R, KC_T,
        KC_LSFT, KC_A, KC_S, KC_D, KC_F, KC_G,
        KC_LCTL, KC_Z, KC_X, KC_C, KC_V, DE_MINS,

        // left thumbs
        KC_COMMA, KC_BSPC, KC_DOT,
        TO(_num), TD(TD_SPC_TAB), KC_ENT,

        // right half main
        KC_Y, KC_U, KC_I, KC_O, KC_P, DE_UDIA,
        KC_H, KC_J, KC_K, KC_L, DE_ODIA, DE_ADIA,
        DE_HASH, KC_B, KC_N, KC_M, DE_SS, KC_RALT,

        // right thumbs
        KC_LWIN, KC_DEL, KC_LALT,
        KC_ENT, TD(TD_SPC_TAB), KC_CAPS
    ),

    [_num] = LAYOUT(
        // left half main
        KC_ESC, DE_PLUS,  KC_7, KC_8, KC_9, DE_MINS,
        KC_LSFT, DE_HASH, KC_4, KC_5, KC_6, DE_CIRC,
        KC_LCTL, DE_LABK, KC_1, KC_2, KC_3, KC_0,

        // left thumbs
        KC_COMMA, KC_BSPC, KC_DOT,
        TO(_base), TD(TD_SPC_TAB), KC_ENT,

        // right half main
        KC_Y, KC_U, KC_I, KC_O, KC_P, DE_UDIA,
        KC_H, KC_J, KC_K, KC_L, DE_ODIA, DE_ADIA,
        KC_0, KC_B, KC_N, KC_M, KC_MINS, KC_RALT,

        // right thumbs
        KC_LWIN, KC_DEL, KC_LALT,
        KC_ENT, TD(TD_SPC_TAB), KC_CAPS
    )
};


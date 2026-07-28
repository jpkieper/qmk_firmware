#include QMK_KEYBOARD_H
#include "keymap_german.h"
#include "sendstring_german.h"
#include "gpio.h"

#define LED_TX D5
#define LED_RX B0

static bool one_handed_mode = false;

void keyboard_post_init_user(void) {
    gpio_set_pin_output(LED_TX);
    gpio_set_pin_output(LED_RX);

    // Pro Micro TX/RX LEDs are usually active-low:
    // high = off, low = on
    gpio_write_pin_high(LED_TX);
    gpio_write_pin_high(LED_RX);
}

layer_state_t layer_state_set_user(layer_state_t state) {
    uint8_t layer = get_highest_layer(state);

    bool bit0 = layer & 0b01;
    bool bit1 = layer & 0b10;

    // LED_TX shows bit 0
    gpio_write_pin(LED_TX, !bit0);

    // LED_RX shows bit 1
    gpio_write_pin(LED_RX, !bit1);

    return state;
}

enum layers {
    _base,
    _num,
    _oneHandLeft,
    _oneHandRight,
    _mod,
};

enum custom_keycodes {
    CK_GRV = SAFE_RANGE,
    MOD,
};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        case CK_GRV:
            if (record->event.pressed) {
                tap_code16(DE_GRV);
                tap_code(KC_SPC);
            }
            return false;

        case MOD:
            if (record->event.pressed) {
                register_code(KC_F24);   // visible to AHK as held CapsLock
                layer_on(_mod);           // activates firmware navigation layer
            } else {
                layer_off(_mod);
                unregister_code(KC_F24);
            }
            return false;
    }

    return true;
}

enum {
    TD_SPC_TAB,
    TD_LAYER_MODE
};

void dance_layer_finished(tap_dance_state_t *state, void *user_data) {
    if (state->count == 1) {
        if (one_handed_mode) {
            uint8_t layer = get_highest_layer(layer_state);

            if (layer == _oneHandLeft) {
                layer_move(_oneHandRight);
            } else {
                layer_move(_oneHandLeft);
            }
        } else {
            layer_invert(_num);
        }
    } else {
        one_handed_mode = !one_handed_mode;

        if (one_handed_mode) {
            layer_move(_oneHandLeft);
        } else {
            layer_move(_base);
        }
    }
}

tap_dance_action_t tap_dance_actions[] = {
    [TD_SPC_TAB]    = ACTION_TAP_DANCE_DOUBLE(KC_SPC, KC_TAB),
    [TD_LAYER_MODE] = ACTION_TAP_DANCE_FN(dance_layer_finished),
};


const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_base] = LAYOUT(
        // left half main
        KC_ESC, KC_Q, KC_W, KC_E, KC_R, KC_T,
        KC_LSFT, KC_A, KC_S, KC_D, KC_F, KC_G,
        KC_LCTL, KC_Z, KC_X, KC_C, KC_V, DE_MINS,

        // left thumbs
        KC_COMMA, KC_BSPC, KC_DOT,
        TD(TD_LAYER_MODE), TD(TD_SPC_TAB), KC_ENT,

        // right half main
        KC_Y, KC_U, KC_I, KC_O, KC_P, DE_UDIA,
        KC_H, KC_J, KC_K, KC_L, DE_ODIA, DE_ADIA,
        DE_HASH, KC_B, KC_N, KC_M, DE_SS, KC_RALT,

        // right thumbs
        KC_LWIN, KC_DEL, KC_LALT,
        KC_ENT, TD(TD_SPC_TAB), MOD
    ),

    [_num] = LAYOUT(
        // left half main
        KC_ESC, DE_PLUS,  KC_7, KC_8, KC_9, DE_MINS,
        KC_LSFT, DE_HASH, KC_4, KC_5, KC_6, DE_CIRC,
        KC_LCTL, DE_LABK, KC_1, KC_2, KC_3, KC_0,

        // left thumbs
        KC_COMMA, KC_BSPC, KC_DOT,
        TD(TD_LAYER_MODE), TD(TD_SPC_TAB), KC_ENT,

        // right half main
        KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, KC_F6,
        KC_F7, KC_F8, KC_F9, KC_F10, KC_F11, KC_F12,
        CK_GRV, KC_F14, KC_F15, KC_F16, KC_F17, KC_F18,

        // right thumbs
        KC_LWIN, KC_DEL, KC_LALT,
        KC_ENT, TD(TD_SPC_TAB), MOD
    ),

    [_oneHandLeft] = LAYOUT(
        KC_ESC,   KC_Q,     KC_W,    KC_E,    KC_R,    KC_T,
        KC_LSFT,  KC_A,     KC_S,    KC_D,    KC_F,    KC_G,
        KC_LCTL,  KC_Z,     KC_X,    KC_C,    KC_V,    KC_B,

        KC_COMMA, KC_BSPC, KC_DOT,
        TD(TD_LAYER_MODE), TD(TD_SPC_TAB), KC_ENT,

        // right half main
        KC_Y, KC_U, KC_I, KC_O, KC_P, DE_UDIA,
        KC_H, KC_J, KC_K, KC_L, DE_ODIA, DE_ADIA,
        DE_HASH, KC_B, KC_N, KC_M, DE_SS, KC_RALT,

        // right thumbs
        KC_LWIN, KC_DEL, KC_LALT,
        KC_ENT, TD(TD_SPC_TAB), MOD
    ),

    [_oneHandRight] = LAYOUT(
        KC_ESC,    KC_P,    KC_O,     KC_I,    KC_U,    DE_Z,
        KC_LSFT,   DE_SS,   KC_L,     KC_K,    KC_J,    KC_H,
        KC_LCTL,   DE_UDIA, DE_ODIA,  DE_ADIA, KC_M,    KC_N,

        KC_COMMA, KC_BSPC, KC_DOT,
        TD(TD_LAYER_MODE), TD(TD_SPC_TAB), KC_ENT,

        // right half main
        KC_Y, KC_U, KC_I, KC_O, KC_P, DE_UDIA,
        KC_H, KC_J, KC_K, KC_L, DE_ODIA, DE_ADIA,
        DE_HASH, KC_B, KC_N, KC_M, DE_SS, KC_RALT,

        // right thumbs
        KC_LWIN, KC_DEL, KC_LALT,
        KC_ENT, TD(TD_SPC_TAB), MOD
    ),

    [_mod] = LAYOUT(
        // left half main: firmware replacement for the CapsLock/AHK navigation layer
        KC_ESC,  LALT(KC_F4), KC_UP,    KC_E,    KC_R,    KC_T,
        KC_LSFT, KC_LEFT,     KC_DOWN,  KC_RGHT, KC_F,    KC_G,
        KC_LCTL, KC_Z,        KC_X,     KC_C,    KC_V,    KC_0,

        // left thumbs
        KC_COMMA, KC_BSPC, KC_DOT,
        TD(TD_LAYER_MODE), TD(TD_SPC_TAB), KC_ENT,

        // right half main: app/macro keys that can still be interpreted by AHK per application
        KC_Y,    KC_U,     KC_I,   KC_O, LCTL(KC_LEFT), LCTL(KC_RGHT),
        KC_H,    KC_PGUP,  KC_K,   KC_L, LALT(KC_LEFT), LALT(KC_RGHT),
        KC_HOME, KC_PGDN,  KC_END, KC_M, DE_SS,         KC_RALT,

        // right thumbs
        KC_LWIN, KC_DEL, KC_LALT,
        KC_ENT, TD(TD_SPC_TAB), KC_TRNS
    ),
};


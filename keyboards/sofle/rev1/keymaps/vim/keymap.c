#include QMK_KEYBOARD_H

// Layer names, so we can write LOWER instead of 1
enum layers {
    BASE,
    LOWER,
    RAISE,
};

// _______ = fall through to the layer below
// XXXXXXX = blank, does nothing

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    /* BASE: plain QWERTY, Esc where Caps Lock usually is.
     * Top-right = Delete (- lives on LOWER). Left inner thumb = Space, right inner thumb = Enter. */
    [BASE] = LAYOUT(
        KC_GRV,  KC_1, KC_2, KC_3, KC_4, KC_5,                        KC_6, KC_7, KC_8,    KC_9,   KC_0,    KC_DEL,
        KC_TAB,  KC_Q, KC_W, KC_E, KC_R, KC_T,                        KC_Y, KC_U, KC_I,    KC_O,   KC_P,    KC_BSPC,
        KC_ESC,  KC_A, KC_S, KC_D, KC_F, KC_G,                        KC_H, KC_J, KC_K,    KC_L,   KC_SCLN, KC_QUOT,
        KC_LSFT, KC_Z, KC_X, KC_C, KC_V, KC_B, KC_MUTE,      KC_MPLY, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT,
                 KC_LCTL, KC_LALT, KC_LGUI, MO(LOWER), KC_SPC,    KC_ENT, MO(RAISE), KC_RGUI, KC_RALT, KC_EQL
    ),

    /* LOWER (hold left thumb): F-keys on top, symbols for coding. - is bottom row, 3rd from left. */
    [LOWER] = LAYOUT(
        _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                        KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_F12,
        _______, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                      KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_PIPE,
        _______, KC_EQL,  KC_MINS, KC_PLUS, KC_LCBR, KC_RCBR, _______,    _______, KC_LBRC, KC_RBRC, KC_UNDS, KC_COLN, KC_BSLS, _______,
                          _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______
    ),

    /* RAISE (hold right thumb): arrows on HJKL, navigation, media, Mac edit keys */
    [RAISE] = LAYOUT(
        QK_BOOT, _______,    _______,    _______,    _______,    _______,                       KC_MPRV, KC_MPLY, KC_MNXT, KC_VOLD, KC_VOLU, KC_MUTE,
        _______, _______,    _______,    _______,    _______,    _______,                       KC_HOME, KC_PGDN, KC_PGUP, KC_END,  XXXXXXX, KC_BSPC,
        _______, _______,    _______,    _______,    _______,    KC_CAPS,                       KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, XXXXXXX, KC_DEL,
        _______, LGUI(KC_Z), LGUI(KC_X), LGUI(KC_C), LGUI(KC_V), LSG(KC_Z), _______,   _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, _______,
                             _______,    _______,    _______,    _______,    _______,   _______, _______, _______, _______, _______
    ),
};

/* Knob turns. Index 0 = left knob, 1 = right knob.
 * ENCODER_CCW_CW(counter-clockwise, clockwise). One line per layer.
 * Left = volume (click = mute), right = prev/next track (click = play/pause). */
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [BASE]  = { ENCODER_CCW_CW(KC_VOLD, KC_VOLU), ENCODER_CCW_CW(KC_MPRV, KC_MNXT) },
    [LOWER] = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [RAISE] = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
};

#ifdef OLED_ENABLE
/* Right screen (wide, 21 chars x 4 lines): what the current layer does. */
static void render_hints(void) {
    bool caps = host_keyboard_led_state().caps_lock;
    switch (get_highest_layer(layer_state)) {
        case LOWER:
            oled_write_ln_P(PSTR("LOWER"), false);
            oled_write_ln_P(PSTR("Top row: F1-F12"), false);
            oled_write_ln_P(PSTR("! @ # $ % ^ & * ( )"), false);
            oled_write_ln_P(PSTR("= - + {} [] _ : \\ |"), false);
            break;
        case RAISE:
            oled_write_ln_P(PSTR("RAISE"), false);
            oled_write_ln_P(PSTR("HJKL arrows  G Caps"), false);
            oled_write_ln_P(PSTR("ZXCV undo/cut/cp/pst"), false);
            oled_write_ln_P(PSTR("Top-left = Reset"), false);
            break;
        default:
            oled_write_P(PSTR("BASE"), false);
            oled_write_ln_P(caps ? PSTR("       CAPS ON") : PSTR(""), caps);
            oled_write_ln_P(PSTR("Lower: F-keys, sym"), false);
            oled_write_ln_P(PSTR("Raise: arrows, nav"), false);
            oled_write_ln_P(PSTR("Caps: Raise + G"), false);
            break;
    }
}

/* Left screen: our own status, matching our layer names.
 * Right screen: layer hints (render_hints above). */
bool oled_task_user(void) {
    if (!is_keyboard_master()) {
        render_hints();
        return false;
    }
    oled_write_ln_P(PSTR("LAYER"), false);
    switch (get_highest_layer(layer_state)) {
        case LOWER:
            oled_write_ln_P(PSTR("Lower"), false);
            break;
        case RAISE:
            oled_write_ln_P(PSTR("Raise"), false);
            break;
        default:
            oled_write_ln_P(PSTR("Base"), false);
            break;
    }
    oled_write_ln_P(PSTR(""), false);

    // Highlighted while held
    uint8_t mods = get_mods() | get_oneshot_mods();
    oled_write_ln_P(PSTR("Shift"), mods & MOD_MASK_SHIFT);
    oled_write_ln_P(PSTR("Ctrl"), mods & MOD_MASK_CTRL);
    oled_write_ln_P(PSTR("Alt"), mods & MOD_MASK_ALT);
    oled_write_ln_P(PSTR("Cmd"), mods & MOD_MASK_GUI);
    oled_write_ln_P(PSTR(""), false);

    led_t leds = host_keyboard_led_state();
    oled_write_ln_P(PSTR("Caps"), leds.caps_lock);
    return false;
}
#endif

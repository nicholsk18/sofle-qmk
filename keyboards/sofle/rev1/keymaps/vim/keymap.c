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
    /* BASE: plain QWERTY letters. Esc where Caps Lock usually is: tap = Esc, hold = Ctrl (for Ctrl+C, Ctrl+L...).
     * Ctrl also in the bottom-left corner and on the right thumb as backups.
     * Left thumbs (outside in):  Alt, Cmd, Lower, Shift, Space
     * Right thumbs (inside out): Enter, Backspace, Raise, Ctrl, Alt
     * Top-right = - (where a regular keyboard has it; Delete is Raise + quote).
     * Knob clicks: left = Mission Control (Ctrl+Up), right = play/pause. */
    [BASE] = LAYOUT(
        KC_GRV,  KC_1, KC_2, KC_3, KC_4, KC_5,                          KC_6, KC_7, KC_8,    KC_9,   KC_0,    KC_MINS,
        KC_TAB,  KC_Q, KC_W, KC_E, KC_R, KC_T,                          KC_Y, KC_U, KC_I,    KC_O,   KC_P,    KC_BSLS,
        LCTL_T(KC_ESC), KC_A, KC_S, KC_D, KC_F, KC_G,                          KC_H, KC_J, KC_K,    KC_L,   KC_SCLN, KC_QUOT,
        KC_LCTL, KC_Z, KC_X, KC_C, KC_V, KC_B, C(KC_UP),       KC_MPLY, KC_N, KC_M, KC_COMM, KC_DOT, KC_SLSH, KC_RSFT,
                 KC_LALT, KC_LGUI, MO(LOWER), KC_LSFT, KC_SPC,    KC_ENT, KC_BSPC, MO(RAISE), KC_RCTL, KC_RALT
    ),

    /* LOWER (hold left thumb): F-keys on top, symbols for coding. - is bottom row, 3rd from left. */
    [LOWER] = LAYOUT(
        _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                        KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,  KC_F11,
        KC_GRV,  KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    KC_F12,
        _______, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                      KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, KC_PIPE,
        _______, KC_EQL,  KC_MINS, KC_PLUS, KC_LCBR, KC_RCBR, _______,    _______, KC_LBRC, KC_RBRC, KC_UNDS, KC_COLN, KC_BSLS, _______,
                          _______, _______, _______, _______, _______,    _______, _______, _______, _______, _______
    ),

    /* RAISE (hold right thumb): Vim-style movement and editing on a Mac.
     * Movement: H J K L arrows, W/B = next/back word, 0/4($) = line start/end, 1/G = top/bottom.
     * Hold the Shift thumb too and the same keys SELECT instead of move (like Vim's visual mode).
     * Editing: Y = copy (yank), D = cut (delete), P = paste (put), U = undo (Shift+U = redo).
     * R = reload (Shift+R = hard reload). Esc = Caps Lock. N/M = next/previous song.
     * , / . = page down/up. Z X C V stay as Mac undo/cut/copy/paste. Top-left = reset for flashing. */
    [RAISE] = LAYOUT(
        QK_BOOT, LGUI(KC_UP), _______,    _______,    LGUI(KC_RGHT), _______,                            KC_MPRV,    KC_MPLY,    KC_MNXT, _______, LGUI(KC_LEFT), _______,
        _______, _______,     LALT(KC_RGHT), _______, LGUI(KC_R),    _______,                            LGUI(KC_C), LGUI(KC_Z), _______, _______, LGUI(KC_V),    KC_BSPC,
        KC_CAPS, _______,     _______,    LGUI(KC_X), _______,       LGUI(KC_DOWN),                      KC_LEFT,    KC_DOWN,    KC_UP,   KC_RGHT, XXXXXXX,       KC_DEL,
        _______, LGUI(KC_Z),  LGUI(KC_X), LGUI(KC_C), LGUI(KC_V),    LALT(KC_LEFT), _______,    _______, KC_MNXT,    KC_MPRV,    KC_PGDN, KC_PGUP, XXXXXXX,       _______,
                              _______,    _______,    _______,       _______,    _______,       _______, _______,    _______,    _______, _______
    ),
};

/* Knob turns. Index 0 = left knob, 1 = right knob.
 * ENCODER_CCW_CW(counter-clockwise, clockwise). One line per layer.
 * Left = switch macOS desktops (Ctrl+Left/Right), click = Mission Control.
 * Right = volume, click = play/pause. */
const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
    [BASE]  = { ENCODER_CCW_CW(C(KC_LEFT), C(KC_RGHT)), ENCODER_CCW_CW(KC_VOLD, KC_VOLU) },
    [LOWER] = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
    [RAISE] = { ENCODER_CCW_CW(_______, _______), ENCODER_CCW_CW(_______, _______) },
};

#ifdef OLED_ENABLE
/* Right screen: upright like the left one (5 characters per line, 16 lines).
 * Layer name at the top, then the most useful keys on that layer, CAPS bar at the bottom. */
static const char *const hints_base[]  = {"BASE", "", "Cmd+", "C/V", "", "Lower", " sym", "Raise", " nav", "", "Caps", "R+Esc"};
static const char *const hints_lower[] = {"LOWER", "", "Top:", "F1-12", "", "Row 3", "!@#$%", "^&*()", "", "Row 4", "=-+{}", "[]_:\\"};
static const char *const hints_raise[] = {"RAISE", "", "HJKL", "W/B", " word", "0/4", " line", "1/G", " t/b", "Y D P", "U R", "Shift", " =sel"};

static void write_lines(const char *const *lines, uint8_t count) {
    oled_set_cursor(0, 0);
    for (uint8_t i = 0; i < 15; i++) {
        // Blank lines after the hints wipe anything a longer layer left behind
        oled_write_ln(i < count ? lines[i] : "", false);
    }
}

static void render_hints(void) {
    switch (get_highest_layer(layer_state)) {
        case LOWER:
            write_lines(hints_lower, ARRAY_SIZE(hints_lower));
            break;
        case RAISE:
            write_lines(hints_raise, ARRAY_SIZE(hints_raise));
            break;
        default:
            write_lines(hints_base, ARRAY_SIZE(hints_base));
            break;
    }
    oled_set_cursor(0, 15);
    bool caps = host_keyboard_led_state().caps_lock;
    oled_write(caps ? "CAPS " : "     ", caps);
}

/* Turn the right screen upright too. sofle.c only rotates the left (main) screen, and
 * re-initialising the screen later scrambled the rows, so set it once at start-up here.
 * oled_init_user gets the value sofle.c picked and can change it. */
oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_270;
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


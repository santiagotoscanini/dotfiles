// Corne (crkbd rev1) keymap. Build and flash: ../../../../README.md
#include QMK_KEYBOARD_H
#include "transactions.h"

// Personal strings for the two macro keys on Raise (MACRO1/MACRO2). They live
// in secrets.h, which git ignores (this repo is public); see secrets.h.example.
// Without it the keys type nothing, so CI and fresh clones still build.
#if __has_include("secrets.h")
#    include "secrets.h"
#endif
#ifndef MACRO1_STRING
#    define MACRO1_STRING ""
#endif
#ifndef MACRO2_STRING
#    define MACRO2_STRING ""
#endif

// Lower + Raise = Adjust (layer_state_set_user). Plain MO() keys rather than
// Tri Layer's TL_LOWR/TL_UPPR, because Layer Lock only holds MO/TT/LT layers.
enum layers { _BASE, _LOWER, _RAISE, _ADJUST };
#define LOWER MO(_LOWER)
#define RAISE MO(_RAISE)

enum custom_keycodes {
    MACRO1 = SAFE_RANGE,
    MACRO2,
};

// Right thumb: tap for right Option (composes characters on macOS: ´, ñ, …),
// double-tap for left Option (Alt in Ghostty, tmux and Neovim).
enum { TD_ALT };
tap_dance_action_t tap_dance_actions[] = {
    [TD_ALT] = ACTION_TAP_DANCE_DOUBLE(KC_RALT, KC_LALT),
};
#define ALT_TD TD(TD_ALT)

// clang-format off
const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    // Left Shift double-tapped is Caps Word (config.h).
    [_BASE] = LAYOUT(
        KC_TAB,  KC_Q,    KC_W,    KC_E,    KC_R,    KC_T,                         KC_Y,    KC_U,    KC_I,    KC_O,    KC_P,    KC_BSPC,
        KC_LCTL, KC_A,    KC_S,    KC_D,    KC_F,    KC_G,                         KC_H,    KC_J,    KC_K,    KC_L,    KC_SCLN, KC_QUOT,
        KC_LSFT, KC_Z,    KC_X,    KC_C,    KC_V,    KC_B,                         KC_N,    KC_M,    KC_COMM, KC_DOT,  KC_SLSH, KC_ESC,
                                            KC_LGUI, LOWER,   KC_SPC,     KC_ENT,  RAISE,   ALT_TD
    ),

    // Numbers, F-keys and arrows (hjkl and an inverted T). QK_LLCK keeps the
    // layer on after Lower is released; press it again, or Lower, to leave.
    [_LOWER] = LAYOUT(
        _______, KC_1,    KC_2,    KC_3,    KC_4,    KC_5,                         KC_6,    KC_7,    KC_8,    KC_9,    KC_0,    _______,
        _______, KC_F1,   KC_F2,   KC_F3,   KC_F4,   KC_F5,                        KC_LEFT, KC_DOWN, KC_UP,   KC_RGHT, KC_UP,   QK_LLCK,
        _______, KC_F6,   KC_F7,   KC_F8,   KC_F9,   KC_F10,                       KC_F11,  KC_F12,  XXXXXXX, KC_LEFT, KC_DOWN, KC_RGHT,
                                            _______, _______, _______,    _______, _______, _______
    ),

    // Symbols.
    [_RAISE] = LAYOUT(
        _______, KC_EXLM, KC_AT,   KC_HASH, KC_DLR,  KC_PERC,                      KC_CIRC, KC_AMPR, KC_ASTR, KC_LPRN, KC_RPRN, _______,
        _______, QK_LLCK, XXXXXXX, XXXXXXX, XXXXXXX, MACRO1,                       KC_MINS, KC_EQL,  KC_LBRC, KC_RBRC, KC_BSLS, KC_GRV,
        _______, XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, MACRO2,                       KC_UNDS, KC_PLUS, KC_LCBR, KC_RCBR, KC_PIPE, KC_TILD,
                                            _______, _______, _______,    _______, _______, _______
    ),

    // Firmware, lighting and media. EE_CLR resets this half's settings.
    [_ADJUST] = LAYOUT(
        QK_BOOT, EE_CLR,  XXXXXXX, XXXXXXX, XXXXXXX, KC_SLEP,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_VOLD, KC_VOLU,
        RM_TOGG, RM_HUEU, RM_SATU, RM_VALU, RM_SPDU, KC_MPLY,                      KC_CAPS, XXXXXXX, XXXXXXX, XXXXXXX, KC_BRID, KC_BRIU,
        RM_NEXT, RM_HUED, RM_SATD, RM_VALD, RM_SPDD, KC_PSCR,                      XXXXXXX, XXXXXXX, XXXXXXX, XXXXXXX, KC_MPRV, KC_MNXT,
                                            _______, _______, _______,    _______, _______, _______
    )
};
// clang-format on

layer_state_t layer_state_set_user(layer_state_t state) {
    return update_tri_layer_state(state, _LOWER, _RAISE, _ADJUST);
}

// Caps Word's default word characters, plus the Option tap dance, so an
// accented capital (Option+e, then E) doesn't end the word.
bool caps_word_press_user(uint16_t keycode) {
    switch (keycode) {
        case KC_A ... KC_Z:
        case KC_MINS:
            add_weak_mods(MOD_BIT(KC_LSFT)); // shift the next key
            return true;
        case KC_1 ... KC_0:
        case KC_BSPC:
        case KC_DEL:
        case KC_UNDS:
        case ALT_TD:
            return true;
        default:
            return false;
    }
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
    switch (keycode) {
        // Shift + Backspace is Delete (there is no Delete key). What Key
        // Overrides do, for about 1 KB less flash.
        case KC_BSPC: {
            static bool delete_held = false;
            if (record->event.pressed) {
                uint8_t mods = get_mods();
                if (mods & MOD_MASK_SHIFT) {
                    del_mods(MOD_MASK_SHIFT);
                    register_code(KC_DEL);
                    set_mods(mods);
                    delete_held = true;
                    return false;
                }
            } else if (delete_held) {
                unregister_code(KC_DEL);
                delete_held = false;
                return false;
            }
            return true;
        }
        case MACRO1:
            if (record->event.pressed) SEND_STRING(MACRO1_STRING);
            return false;
        case MACRO2:
            if (record->event.pressed) SEND_STRING(MACRO2_STRING);
            return false;
    }
    return true;
}

// ---- Split: keep the right half in step ----

// Caps Word lives on the left half (it has USB); the right half needs it for
// its caps colour. The left sends it whenever it changes.
static bool remote_caps_word;

static bool caps_word_active(void) {
    return is_keyboard_master() ? is_caps_word_on() : remote_caps_word;
}

static void caps_word_sync_handler(uint8_t in_len, const void *in, uint8_t out_len, void *out) {
    remote_caps_word = *(const bool *)in;
}

void keyboard_post_init_user(void) {
    transaction_register_rpc(SYNC_CAPS_WORD, caps_word_sync_handler);
}

void housekeeping_task_user(void) {
    if (is_keyboard_master()) {
        static bool sent = false;
        bool        now  = is_caps_word_on();
        if (now != sent && transaction_rpc_send(SYNC_CAPS_WORD, sizeof(now), &now)) {
            sent = now;
        }
    } else {
        // The right half gets the lighting settings from the left but never
        // saves them, so after a change it would start up with its old ones
        // until the halves connect. Save what arrives; EEPROM is only written
        // when the bytes differ.
        static rgb_config_t saved;
        if (memcmp(&saved, &rgb_matrix_config, sizeof(saved)) != 0) {
            saved = rgb_matrix_config;
            eeconfig_update_rgb_matrix(&rgb_matrix_config);
        }
    }
}

// ---- RGB: layer and caps colours ----

// Each layer tints the whole board; Caps Lock or Caps Word tints the base
// layer green. The colours follow the brightness setting (RM_VALU/RM_VALD)
// instead of driving every LED at full power.
bool rgb_matrix_indicators_advanced_user(uint8_t led_min, uint8_t led_max) {
    uint8_t hue;
    switch (get_highest_layer(layer_state)) {
        case _LOWER:
            hue = 165; // blue
            break;
        case _RAISE:
            hue = 0; // red
            break;
        case _ADJUST:
            hue = 40; // amber
            break;
        default:
            if (!host_keyboard_led_state().caps_lock && !caps_word_active()) {
                return false;
            }
            hue = 85; // green
    }
    rgb_t rgb = hsv_to_rgb((hsv_t){hue, 255, rgb_matrix_get_val()});
    for (uint8_t i = led_min; i < led_max; i++) {
        rgb_matrix_set_color(i, rgb.r, rgb.g, rgb.b);
    }
    return false;
}

// ---- OLED ----
// Both screens are vertical, 5 characters wide. Glyphs are in glcdfont.c.
// The left one shows a logo, the layer, the modifiers and words per minute;
// the right one only the logo. Both sleep after OLED_TIMEOUT (config.h).

#ifdef OLED_ENABLE

oled_rotation_t oled_init_user(oled_rotation_t rotation) {
    return OLED_ROTATION_270;
}

static void render_logo(void) {
    static const char PROGMEM logo[] = {
        0x04, 0x01, 0x02, 0x03, 0x04, // first glyph is the filled top corner
        0x80, 0x81, 0x82, 0x83, 0x84, //
        0xa0, 0xa1, 0xa2, 0xa3, 0xa4, //
        0xc0, 0xc1, 0xc2, 0xc3, 0xc4, 0,
    };
    oled_write_P(logo, false);
}

// A 3x3 icon per layer, one row of the font apart (0x20).
static void render_layer(void) {
    static const uint8_t PROGMEM icon[] = {
        [_BASE] = 0x94, [_LOWER] = 0x9a, [_RAISE] = 0x97, [_ADJUST] = 0x9d,
    };
    uint8_t glyph = pgm_read_byte(&icon[get_highest_layer(layer_state)]);
    for (uint8_t row = 0; row < 3; row++, glyph += 0x20) {
        oled_write_char(' ', false);
        oled_write_char(glyph, false);
        oled_write_char(glyph + 1, false);
        oled_write_char(glyph + 2, false);
        oled_write_char(' ', false);
    }
}

// Two modifier icons side by side, each 2x2 glyphs, joined by a middle column
// whose glyph depends on which of the two is on.
typedef struct {
    uint8_t off[2], on[2]; // top-left glyph of each row
} mod_icon_t;

static void render_mod_pair(mod_icon_t left, bool left_on, mod_icon_t right, bool right_on) {
    for (uint8_t row = 0; row < 2; row++) {
        uint8_t l = left_on ? left.on[row] : left.off[row];
        uint8_t r = right_on ? right.on[row] : right.off[row];
        oled_write_char(l, false);
        oled_write_char(l + 1, false);
        oled_write_char(0xc5 + row + (left_on ? 2 : 0) + (right_on ? 4 : 0), false);
        oled_write_char(r, false);
        oled_write_char(r + 1, false);
    }
}

static void render_mods(void) {
    static const mod_icon_t gui   = {{0x85, 0xa5}, {0x8d, 0xad}};
    static const mod_icon_t alt   = {{0x87, 0xa7}, {0x8f, 0xaf}};
    static const mod_icon_t ctrl  = {{0x89, 0xa9}, {0x91, 0xb1}};
    static const mod_icon_t shift = {{0x8b, 0xab}, {0xcd, 0xcf}};

    uint8_t mods = get_mods() | get_weak_mods();
    bool    caps = host_keyboard_led_state().caps_lock || is_caps_word_on();
    render_mod_pair(gui, mods & MOD_MASK_GUI, alt, mods & MOD_MASK_ALT);
    render_mod_pair(ctrl, mods & MOD_MASK_CTRL, shift, (mods & MOD_MASK_SHIFT) || caps);
}

bool oled_task_user(void) {
    render_logo();
    if (is_keyboard_master()) {
        oled_write_P(PSTR("     "), false);
        render_layer();
        oled_write_P(PSTR("     "), false);
        render_mods();
        oled_write_P(PSTR("      WPM  "), false);
        oled_write(get_u8_str(get_current_wpm(), ' '), false);
    }
    return false;
}

#endif

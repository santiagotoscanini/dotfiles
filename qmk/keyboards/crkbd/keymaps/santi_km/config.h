// Keymap settings on top of keyboards/crkbd/{info.json,rev1/keyboard.json} in
// QMK Firmware. Options: https://docs.qmk.fm/config_options
#pragma once

// ---- Split ----
// Only what the right half uses travels over the TRRS cable. The right half
// draws the layer and caps colours, so it needs the layer and host LED state.
// Its OLED shows a static logo, so mods and WPM stay on the left half.
// Keypresses already reach it for the splash effect (crkbd/rev1 sets
// split.transport.sync.matrix_state). https://docs.qmk.fm/features/split_keyboard
#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_LED_STATE_ENABLE
#define SPLIT_OLED_ENABLE      // both OLEDs sleep and wake together
#define SPLIT_WATCHDOG_ENABLE  // a half that wrongly thinks it has USB reboots
// One user transaction: Caps Word state, for the right half's caps colour.
#define SPLIT_TRANSACTION_IDS_USER SYNC_CAPS_WORD

// ---- Typing ----
// Double-tapping Shift turns on Caps Word (CONSTANT_NAMES), which ends at the
// first non-word key. Caps Lock itself is on the Adjust layer.
#define DOUBLE_TAP_SHIFT_TURNS_ON_CAPS_WORD
#define CAPS_WORD_IDLE_TIMEOUT 3000
// A locked layer (QK_LLCK) unlocks itself after a minute without typing.
#define LAYER_LOCK_IDLE_TIMEOUT 60000

// ---- OLED ----
#define OLED_FONT_H "keyboards/crkbd/keymaps/santi_km/glcdfont.c"
#define OLED_TIMEOUT 30000  // ms without a keypress before both screens sleep

// ---- RGB Matrix ----
// https://docs.qmk.fm/features/rgb_matrix
// Effects are opt-in: only these two are compiled. Reactive effects switch on
// keypress tracking by themselves.
#define ENABLE_RGB_MATRIX_SOLID_COLOR
#define ENABLE_RGB_MATRIX_MULTISPLASH
// What an EEPROM reset (QK_CLEAR_EEPROM, or Bootmagic) starts from. Both
// halves must agree, so flash both and reset both. Brightness stays at the
// Corne's limit of 120 (of 255): 54 LEDs at full draw more than USB gives,
// and the right half, at the end of the TRRS cable, is the first to brown out.
#define RGB_MATRIX_DEFAULT_MODE RGB_MATRIX_MULTISPLASH
// Magenta: QMK's default red is also the Raise layer's colour (keymap.c), so
// Raise would change nothing in SOLID_COLOR. RM_HUEU/RM_HUED change it.
#define RGB_MATRIX_DEFAULT_HUE 213
#define RGB_MATRIX_DEFAULT_SPD 64
#define RGB_MATRIX_SLEEP  // LEDs off while the computer sleeps
#define RGB_MATRIX_HUE_STEP 8
#define RGB_MATRIX_SAT_STEP 16
#define RGB_MATRIX_VAL_STEP 16
#define RGB_MATRIX_SPD_STEP 16

// ---- Size ----
// The ATmega32u4 has 28 KB for firmware and 2.5 KB of RAM.
// https://docs.qmk.fm/squeezing_avr
#define LAYER_STATE_8BIT  // 4 layers fit in 8 bits
#define NO_ACTION_ONESHOT
#define NO_MUSIC_MODE

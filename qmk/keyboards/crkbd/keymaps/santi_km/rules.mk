# On top of keyboards/crkbd/{info.json,rev1/keyboard.json} in QMK Firmware.
# Features: https://docs.qmk.fm/config_options#feature-options

# Elite-C controllers. Pro Micros would be caterina.
BOOTLOADER = atmel-dfu

# Lighting: RGB Matrix only. rev1 also turns on the older RGB Light, which
# would compile a second LED system that nothing uses.
RGB_MATRIX_ENABLE = yes
RGBLIGHT_ENABLE = no

OLED_ENABLE = yes
OLED_DRIVER = ssd1306
WPM_ENABLE = yes  # words per minute on the left OLED

CAPS_WORD_ENABLE = yes
LAYER_LOCK_ENABLE = yes
TAP_DANCE_ENABLE = yes

# ---- Size (https://docs.qmk.fm/squeezing_avr) ----
LTO_ENABLE = yes
NKRO_ENABLE = no         # 6 keys at once (plus modifiers) is plenty for typing; saves 64 B of RAM
MAGIC_ENABLE = no        # no Magic keycodes (swap Ctrl/GUI, …)
SPACE_CADET_ENABLE = no
GRAVE_ESC_ENABLE = no
MOUSEKEY_ENABLE = no
CONSOLE_ENABLE = no      # yes (and flash space) to read `qmk console`
COMMAND_ENABLE = no
AVR_USE_MINIMAL_PRINTF = yes
# GCC turns large switch statements into lookup tables, which AVR keeps in
# RAM: 110 bytes of the 2.5 KB, for 138 bytes of flash.
EXTRAFLAGS += -fno-tree-switch-conversion

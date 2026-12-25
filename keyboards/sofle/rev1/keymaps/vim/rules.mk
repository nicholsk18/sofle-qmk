# Generic RP2040 Pro Micro clone (Teyleten etc.)
CONVERT_TO = rp2040_ce

OLED_ENABLE = yes
ENCODER_ENABLE = yes
ENCODER_MAP_ENABLE = yes
EXTRAKEY_ENABLE = yes
MOUSEKEY_ENABLE = yes
RGBLIGHT_ENABLE = no
RGB_MATRIX_ENABLE = no
CONSOLE_ENABLE = no
LTO_ENABLE = yes

# Our own key scanning (matrix.c): each half scans in its own diode direction
# CUSTOM_MATRIX = lite
# SRC += matrix.c

#pragma once

// Left half is plugged into USB and runs the show
#define MASTER_LEFT

// The right half's diodes are soldered backwards, so that half is scanned
// ROW2COL instead of the normal COL2ROW (see matrix.c)
#define REVERSED_DIODES_RIGHT

// Send layer and Caps Lock state to the right half so its screen can show hints
#define SPLIT_LAYER_STATE_ENABLE
#define SPLIT_LED_STATE_ENABLE

// Right screen sleeps and wakes together with the left one
#define SPLIT_OLED_ENABLE

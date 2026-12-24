/* Custom key scanning for a Sofle where the two halves have opposite diodes.
 *
 * QMK normally scans the whole keyboard one way (COL2ROW or ROW2COL).
 * This board's left half has every diode reversed, so each half scans
 * in the direction that matches its own diodes.
 *
 * COL2ROW (diode stripe toward the row):  drive a ROW low, read the COLUMNS.
 * ROW2COL (diode stripe toward the column): drive a COLUMN low, read the ROWS.
 *
 * Enabled by CUSTOM_MATRIX = lite in rules.mk. QMK's split code still handles
 * debouncing and sending the other half's keys over the TRRS cable;
 * this file only scans the keys on the half it is running on.
 */
#include "quantum.h"
#include "split_util.h"

#define ROWS_PER_HAND (MATRIX_ROWS / 2)

static const pin_t row_pins[ROWS_PER_HAND] = MATRIX_ROW_PINS;
static const pin_t col_pins[MATRIX_COLS]   = MATRIX_COL_PINS;

/* Which half has reversed diodes. Set in config.h. */
static bool this_half_reversed(void) {
#if defined(REVERSED_DIODES_LEFT)
    return isLeftHand;
#elif defined(REVERSED_DIODES_RIGHT)
    return !isLeftHand;
#else
    return false;
#endif
}

/* Pull a pin low to "select" it; float it back up (input + pull-up) to release. */
static inline void select_pin(pin_t pin) {
    gpio_set_pin_output(pin);
    gpio_write_pin_low(pin);
}

static inline void unselect_pin(pin_t pin) {
    gpio_set_pin_input_high(pin);
}

void matrix_init_custom(void) {
    // Everything starts as an input with pull-up: unselected, reading high.
    for (uint8_t r = 0; r < ROWS_PER_HAND; r++) unselect_pin(row_pins[r]);
    for (uint8_t c = 0; c < MATRIX_COLS; c++) unselect_pin(col_pins[c]);
}

/* Normal direction: one row at a time, see which columns got pulled low. */
static void scan_col2row(matrix_row_t next[]) {
    for (uint8_t r = 0; r < ROWS_PER_HAND; r++) {
        select_pin(row_pins[r]);
        matrix_output_select_delay();
        for (uint8_t c = 0; c < MATRIX_COLS; c++) {
            if (!gpio_read_pin(col_pins[c])) next[r] |= (MATRIX_ROW_SHIFTER << c);
        }
        unselect_pin(row_pins[r]);
        matrix_output_unselect_delay(r, next[r] != 0);
    }
}

/* Reversed direction: one column at a time, see which rows got pulled low. */
static void scan_row2col(matrix_row_t next[]) {
    for (uint8_t c = 0; c < MATRIX_COLS; c++) {
        select_pin(col_pins[c]);
        matrix_output_select_delay();
        bool any = false;
        for (uint8_t r = 0; r < ROWS_PER_HAND; r++) {
            if (!gpio_read_pin(row_pins[r])) {
                next[r] |= (MATRIX_ROW_SHIFTER << c);
                any = true;
            }
        }
        unselect_pin(col_pins[c]);
        matrix_output_unselect_delay(c, any);
    }
}

bool matrix_scan_custom(matrix_row_t current_matrix[]) {
    matrix_row_t next[ROWS_PER_HAND] = {0};

    if (this_half_reversed()) {
        scan_row2col(next);
    } else {
        scan_col2row(next);
    }

    bool changed = memcmp(current_matrix, next, sizeof(next)) != 0;
    if (changed) memcpy(current_matrix, next, sizeof(next));
    return changed;
}

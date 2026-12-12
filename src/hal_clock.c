/**
 * @file
 * @author Ceyhun Şen
 *
 * @brief Configures system input clock.
 * */

// SPDX-FileCopyrightText: 2026 Ceyhun Şen <ceyhuusen@gmail.com>
// SPDX-License-Identifier: MIT

#include "hal_clock.h"

#include <avr/io.h>
#include <avr/power.h>
#include <avr/sfr_defs.h>

/// Default RC oscillator frequency
#define INTERNAL_RC_OSCILLATOR_FREQ_KHZ 8000

/**
 * @brief Returns current oscillator calibration value.
 * @returns Parsed calibration value with range.
 */
struct hal_clock_oscillator_calibration
hal_clock_read_oscillator_calibration() {
    uint8_t raw = OSCCAL;

    struct hal_clock_oscillator_calibration calibration_val = {
        .range = (raw >> 7) & 1,
        .calibration_value = raw & ((1 << 7) - 1),
    };

    return calibration_val;
}

/**
 * @brief Changes calibration value of the internal.
 * @param value New calibration range and value.
 */
void hal_clock_write_oscillator_calibration_value(
    struct hal_clock_oscillator_calibration value) {
    OSCCAL = (value.range << 7) | (value.calibration_value);
}

/**
 * @brief Returns current prescaler value.
 * @return Current prescaler value in #hal_clock_prescaler_division_rates type.
 */
enum hal_clock_prescaler_division_rates hal_clock_get_clock_prescaler() {
    return (enum hal_clock_prescaler_division_rates)clock_prescale_get();
}

/**
 * @brief Changes clock prescaler.
 * @param divisor Division value up to 256.
 */
enum hal_result_clock hal_clock_change_clock_prescaler(
    enum hal_clock_prescaler_division_rates divisor) {
    if (divisor > hal_clock_prescaler_256) {
        return hal_result_clock_invalid_prescaler;
    }

    // Enable prescaler.
    CLKPR = 1 << 7;
    loop_until_bit_is_clear(CLKPR, 7);

    // Write divisor.
    CLKPR = divisor;

    return hal_result_clock_ok;
}

/**
 * @brief Returns system clock frequency in kHz.
 */
uint16_t hal_clock_get_clock_frequency() {
    uint16_t ret;
    enum hal_clock_prescaler_division_rates divisor;

    divisor = hal_clock_get_clock_prescaler();

    ret = INTERNAL_RC_OSCILLATOR_FREQ_KHZ / (divisor + 1);

    return ret;
}

/**
 * @file
 * @author Ceyhun Şen
 *
 * @brief Timer0 module, extra functionalities.
 * */

// SPDX-FileCopyrightText: 2026 Ceyhun Şen <ceyhuusen@gmail.com>
// SPDX-License-Identifier: MIT

#include "hal_clock.h"
#include "hal_timer0.h"

/**
 * @brief Determines clock speed and sets Timer0 frequency.
 *
 * @param frequency Target frequency of the Timer0 output.
 */
enum hal_result_timer0 hal_timer0_set_frequency(uint16_t frequency) {
    uint32_t clk_io_frequency, prescaler;
    enum hal_clock_prescaler_division_rates divisor;
    enum hal_result_clock prescaler_result;

    clk_io_frequency = hal_clock_get_clock_frequency();
    prescaler = hal_clock_get_clock_prescaler();

    // f_OCnxPWM = f_clk_I/O / (N * 256)
    // (N * 256) = f_clk_I/O / f_OCnxPWM
    // N = f_clk_I/O / (f_OCnxPWM * 256)
    prescaler = clk_io_frequency / (frequency * 256);

    // TODO: Check limits
    divisor = prescaler;

    if (hal_clock_change_clock_prescaler(divisor) != hal_result_clock_ok) {
        // TODO: Return new error
        return hal_result_timer0_invalid_clock_source;
    }

    return hal_result_timer0_ok;
}

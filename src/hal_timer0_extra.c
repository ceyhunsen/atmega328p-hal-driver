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
 */
enum hal_result_timer0 hal_timer0_set_frequency(uint16_t frequency) {
    uint32_t freq;

    freq = hal_clock_get_clock_frequency();

    return hal_result_clock_ok;
}

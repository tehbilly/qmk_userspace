/* Copyright 2020 Christopher Courtney, aka Drashna Jael're  (@drashna) <drashna@live.com>
 * Copyright 2019 Sunjun Kim
 * Copyright 2020 Ploopy Corporation
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 2 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
#include <stdint.h>
#include "keyboard.h"
#include "keycodes.h"
#include "pointing_device.h"
#include "print.h"
#include QMK_KEYBOARD_H
#include "raw_hid.h"

static uint16_t last_cpi = 0;

report_mouse_t pointing_device_task_user(report_mouse_t mouse_report) {
    uint16_t current_cpi = pointing_device_get_cpi();

    // If DPI changes, send some raw magic down to let any listeners know
    if (current_cpi != last_cpi) {
        uint8_t packet[32] = {0};

        packet[0] = 0x0A; // Command: DPI Changed
        packet[1] = (current_cpi >> 8) & 0xFF;  // DPI High Byte
        packet[2] = current_cpi & 0xFF;         // DPI Low Byte

        // Dispatch down the HID pipe to the OS
        raw_hid_send(packet, 32);

        last_cpi = current_cpi;
    }

    return mouse_report;
}

void raw_hid_receive(uint8_t *data, uint8_t length) {
    if (length != 32) return;

    // Our custom commands
    uint8_t command_id = data[0];

    switch (command_id) {
        case 0x01: {
            // Fetch CPI from the PMW3360
            uint16_t current_dpi = pointing_device_get_cpi();

            // Prepare the response
            uint8_t response[32] = {0};
            response[0] = 0x02;
            response[1] = (current_dpi >> 8) & 0xFF;
            response[2] = current_dpi & 0xFF;

            raw_hid_send(response, 32);
            break;
        }

        default:
            // Unknown or unhandled command
            break;
    }
}

enum custom_layers {
    _BASE = 0,
    _UTILITY
};

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
    [_BASE] = LAYOUT(
        MS_BTN1,
        MS_BTN3,
        MS_BTN2,
        DRAG_SCROLL,
        MO(_UTILITY)
    ),
    [_UTILITY] = LAYOUT(
        MS_BTN4,
        QK_BOOTLOADER,
        KC_TRNS,
        DPI_CONFIG,
        KC_TRNS
    ),
};

void keyboard_post_init_user(void) {
    print("Oh, post init callback called.");
}

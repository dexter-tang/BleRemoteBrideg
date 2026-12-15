/*
 * MiRemoteBridge - optional BLEClient compatibility hook
 *
 * Some operator BLE HID remotes drop the link when Arduino-ESP32's BLEClient
 * sends an MTU exchange request inside the GAP connect event. The bundled
 * patch under patches/ adds a per-peer switch to the BLE library. This header
 * keeps the firmware source valid when that patch has not been applied.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#pragma once

extern bool bleClientSkipMtuExchange;

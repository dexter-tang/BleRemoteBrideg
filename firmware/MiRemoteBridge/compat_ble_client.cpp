/*
 * MiRemoteBridge - optional BLEClient compatibility hook
 *
 * The weak definition lets the project compile against a stock
 * Arduino-ESP32 3.3.11 core. When patches/arduino-esp32-3.3.11-bleclient.patch
 * is applied, the strong definition in BLEClient.cpp wins and the conditional
 * MTU exchange in that file starts working.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include "compat_ble_client.h"

__attribute__((weak)) bool bleClientSkipMtuExchange = false;

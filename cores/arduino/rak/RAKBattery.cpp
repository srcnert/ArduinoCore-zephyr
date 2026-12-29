/*
 * Copyright (c) 2026 RAKwireless Technology Limited
 * SPDX-License-Identifier: Apache-2.0
 */

/**
 * @file RAKBattery.cpp
 * @brief Implementation of the RUI-compatible battery API.
 */

#include <rak/battery.h>
#include <rak/RAKBattery.h>

float rak::RAKBattery::get() {
	int mv = rak_battery_get_mv();
	if (mv < 0) {
		return 0.0f;
	}

	return mv / 1000.0f;
}

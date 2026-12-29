/*
 * Copyright (c) 2026 RAKwireless Technology Limited
 * SPDX-License-Identifier: Apache-2.0
 */

#include <string.h>

#include <zephyr/llext/symbol.h>
#include <zephyr/logging/log.h>

#include <rzi/at/at.h>
#include <rzi/err.h>

#include <rak/pword.h>

#include "rzi_settings.h"

LOG_MODULE_DECLARE(rak_settings);

#define PWORD_KEY     "rzi/pword"
#define PWORD_SIZE    17
#define PWORD_DEFAULT "00000000"

int rak_pword_get(char *buf, size_t size) {
	char stored[PWORD_SIZE];

	if (size <= RAK_PWORD_MAX_LEN) {
		return -RZI_ERR_INVALID_PARAM;
	}

	ssize_t len = rak_rzi_settings_read(PWORD_KEY, stored, sizeof(stored));
	if (len < 0) {
		LOG_ERR("Failed to load %s: %s", PWORD_KEY, rzi_err_str((int)len));
	} else if (len != 0 && len != sizeof(stored)) {
		LOG_ERR("Wrong size of %s: %d", PWORD_KEY, (int)len);
	}

	if (len == sizeof(stored) && stored[0] != '\0') {
		stored[RAK_PWORD_MAX_LEN] = '\0';
		strcpy(buf, stored);
	} else {
		strcpy(buf, PWORD_DEFAULT);
	}

	return 0;
}

int rak_pword_set(const char *pword) {
	char stored[PWORD_SIZE] = {0};
	size_t len = pword != NULL ? strlen(pword) : 0;

	if (len == 0 || len > RAK_PWORD_MAX_LEN) {
		return -RZI_ERR_INVALID_PARAM;
	}

	for (size_t i = 0; i < len; i++) {
		unsigned char c = (unsigned char)pword[i];

		/* AT+PWORD cannot send a '?' */
		if (c < 0x20 || c > 0x7e || c == '?') {
			return -RZI_ERR_INVALID_PARAM;
		}
	}

	memcpy(stored, pword, len);

	int rc = rak_rzi_settings_write(PWORD_KEY, stored, sizeof(stored));
	if (rc != 0) {
		LOG_ERR("Failed to save %s: %s", PWORD_KEY, rzi_err_str(rc));
		return rc;
	}

	rc = rzi_at_set_password(pword);
	if (rc != 0) {
		LOG_ERR("Failed to apply the AT password: %s", rzi_err_str(rc));
		return rc;
	}

	return 0;
}

int rak_pword_reset(void) {
	int rc = rak_rzi_settings_write(PWORD_KEY, NULL, 0);
	if (rc != 0) {
		LOG_ERR("Failed to delete %s: %s", PWORD_KEY, rzi_err_str(rc));
		return rc;
	}

	rc = rzi_at_set_password(PWORD_DEFAULT);
	if (rc != 0) {
		LOG_ERR("Failed to set default password: %s", rzi_err_str(rc));
		return rc;
	}

	return 0;
}

void rak_pword_lock(bool locked) {
	rzi_at_set_locked(locked);
}

EXPORT_SYMBOL(rak_pword_get);
EXPORT_SYMBOL(rak_pword_set);
EXPORT_SYMBOL(rak_pword_lock);

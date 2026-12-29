/*
 * Copyright (c) 2026 RAKwireless Technology Limited
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __RAK_RZI_SETTINGS_H__
#define __RAK_RZI_SETTINGS_H__

#include <stddef.h>
#include <sys/types.h>

/*
 * RZI's AT commands keep their values in the Zephyr settings, as rzi/<key>.
 * rzi_storage_read() and rzi_storage_write() cannot reach them: they use the
 * user storage.
 */

/**
 * @brief Reads one of RZI's settings.
 *
 * @param name Full name, rzi/<key>.
 * @param buf  Buffer for the value.
 * @param size Size of the buffer.
 * @return Length of the value, 0 if it is not stored, a negative rzi_err code
 *         on failure.
 */
ssize_t rak_rzi_settings_read(const char *name, void *buf, size_t size);

/**
 * @brief Saves or deletes one of RZI's settings. With CONFIG_RZI_POWER, the
 *        SoC stays out of the low-power states until it is done.
 *
 * @param name  Full name, rzi/<key>.
 * @param value New value, NULL to delete the setting.
 * @param size  Size of the value, 0 to delete the setting.
 * @return 0 on success, a negative rzi_err code on failure.
 */
int rak_rzi_settings_write(const char *name, const void *value, size_t size);

#endif /* __RAK_RZI_SETTINGS_H__ */

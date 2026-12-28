/*
 * Copyright (c) 2026 RAKwireless Technology Limited
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef __RAK_RZI_SETTINGS_H__
#define __RAK_RZI_SETTINGS_H__

/*
 * RZI's AT commands keep their values in the Zephyr settings, as rzi/<key>.
 * rzi_storage_read() and rzi_storage_write() cannot reach them: they use the
 * user storage.
 */

/**
 * @brief Lets RZI prepare the settings; call it before settings_*().
 *
 * @return 0 on success, -EIO on failure.
 */
int rak_rzi_settings_init(void);

#endif /* __RAK_RZI_SETTINGS_H__ */

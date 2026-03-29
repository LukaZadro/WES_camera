#pragma once

#include "esp_err.h"
#include "esp_camera.h"

/**
 * Initialize the OV2640 camera.
 * Must be called before any frame capture.
 * Requires PSRAM to be available (see sdkconfig.defaults).
 *
 * @return ESP_OK on success, error code on failure
 */
esp_err_t camera_init(void);

/**
 * Capture a single JPEG frame.
 * Caller MUST call esp_camera_fb_return(fb) after processing the frame,
 * otherwise the frame buffer pool is exhausted and future calls will block.
 *
 * @return Pointer to camera frame buffer, or NULL on failure
 */
camera_fb_t *camera_capture(void);

#pragma once

#include "esp_err.h"

/**
 * Start the HTTP streaming server.
 *
 * Registers two endpoints:
 *   GET /stream   - Continuous MJPEG multipart stream (~20fps)
 *   GET /capture  - Single JPEG frame snapshot
 *
 * @return ESP_OK on success
 */
esp_err_t http_server_start(void);

/**
 * Stop the HTTP streaming server.
 */
void http_server_stop(void);

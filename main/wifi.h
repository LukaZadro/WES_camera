#pragma once

#include "esp_err.h"

/**
 * Initialize WiFi in station mode and connect to the configured AP.
 * Blocks until an IP address is obtained.
 * Automatically reconnects on disconnection.
 *
 * @return ESP_OK on successful connection
 */
esp_err_t wifi_init_sta(void);

#include <stdio.h>
#include "nvs_flash.h"
#include "esp_log.h"
#include "camera.h"
#include "wifi.h"
#include "http_server.h"

static const char *TAG = "main";

void app_main(void)
{
    // NVS must be initialized before WiFi
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    // Initialize camera first (does not require network)
    ESP_LOGI(TAG, "Initializing camera...");
    ESP_ERROR_CHECK(camera_init());

    // Connect to WiFi (blocks until IP obtained)
    ESP_LOGI(TAG, "Connecting to WiFi...");
    ESP_ERROR_CHECK(wifi_init_sta());

    // Start HTTP server
    ESP_LOGI(TAG, "Starting HTTP server...");
    ESP_ERROR_CHECK(http_server_start());

    ESP_LOGI(TAG, "Ready. Open the stream URL printed above in your mobile app.");
}

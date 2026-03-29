#include "camera.h"
#include "camera_pins.h"
#include "esp_log.h"
#include "driver/ledc.h"

static const char *TAG = "camera";

esp_err_t camera_init(void)
{
    camera_config_t config = {
        .pin_pwdn       = CAM_PIN_PWDN,
        .pin_reset      = CAM_PIN_RESET,
        .pin_xclk       = CAM_PIN_XCLK,
        .pin_sccb_sda   = CAM_PIN_SIOD,
        .pin_sccb_scl   = CAM_PIN_SIOC,

        .pin_d7         = CAM_PIN_D7,
        .pin_d6         = CAM_PIN_D6,
        .pin_d5         = CAM_PIN_D5,
        .pin_d4         = CAM_PIN_D4,
        .pin_d3         = CAM_PIN_D3,
        .pin_d2         = CAM_PIN_D2,
        .pin_d1         = CAM_PIN_D1,
        .pin_d0         = CAM_PIN_D0,

        .pin_vsync      = CAM_PIN_VSYNC,
        .pin_href       = CAM_PIN_HREF,
        .pin_pclk       = CAM_PIN_PCLK,

        .xclk_freq_hz   = 20000000,
        .ledc_timer     = LEDC_TIMER_0,
        .ledc_channel   = LEDC_CHANNEL_0,

        .pixel_format   = PIXFORMAT_JPEG,
        .frame_size     = FRAMESIZE_VGA,   // 640x480
        .jpeg_quality   = 12,              // 0-63, lower = better quality
        .fb_count       = 2,               // double-buffer for smooth streaming
        .fb_location    = CAMERA_FB_IN_PSRAM,
        .grab_mode      = CAMERA_GRAB_WHEN_EMPTY,
    };

    esp_err_t ret = esp_camera_init(&config);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Camera init failed (0x%x): %s", ret, esp_err_to_name(ret));
        return ret;
    }

    // Print sensor identity to serial monitor
    sensor_t *s = esp_camera_sensor_get();
    if (s != NULL) {
        ESP_LOGI(TAG, "-----------------------------");
        ESP_LOGI(TAG, "Camera sensor detected:");
        ESP_LOGI(TAG, "  PID (Product ID) : 0x%04X", s->id.PID);
        ESP_LOGI(TAG, "  MID (Manuf. ID)  : 0x%02X%02X", s->id.MIDH, s->id.MIDL);
        // OV2640 PID = 0x2642, OV3660 = 0x3660, OV5640 = 0x5640
        ESP_LOGI(TAG, "-----------------------------");

        s->set_brightness(s, 0);    // -2 to 2
        s->set_contrast(s, 0);      // -2 to 2
        s->set_saturation(s, 0);    // -2 to 2
        s->set_whitebal(s, 1);      // auto white balance on
        s->set_exposure_ctrl(s, 1); // auto exposure on
        s->set_gain_ctrl(s, 1);     // auto gain on
    }

    ESP_LOGI(TAG, "Camera initialized: VGA JPEG, quality %d", config.jpeg_quality);
    return ESP_OK;
}

camera_fb_t *camera_capture(void)
{
    camera_fb_t *fb = esp_camera_fb_get();
    if (fb == NULL) {
        ESP_LOGE(TAG, "Frame capture failed");
    }
    return fb;
}

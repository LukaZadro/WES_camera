#include "http_server.h"
#include "camera.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

static const char *TAG = "http_server";
static httpd_handle_t s_server = NULL;

// MJPEG multipart stream constants
#define MJPEG_BOUNDARY          "frame"
#define MJPEG_CONTENT_TYPE      "multipart/x-mixed-replace;boundary=" MJPEG_BOUNDARY
#define MJPEG_BOUNDARY_HDR      "\r\n--" MJPEG_BOUNDARY "\r\n"
#define MJPEG_PART_HDR_FMT      "Content-Type: image/jpeg\r\nContent-Length: %zu\r\n\r\n"


// ── /capture handler ─────────────────────────────────────────────────────────

static esp_err_t capture_handler(httpd_req_t *req)
{
    camera_fb_t *fb = camera_capture();
    if (fb == NULL) {
        httpd_resp_send_500(req);
        return ESP_FAIL;
    }

    httpd_resp_set_type(req, "image/jpeg");
    httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");

    esp_err_t ret = httpd_resp_send(req, (const char *)fb->buf, fb->len);
    esp_camera_fb_return(fb);

    if (ret != ESP_OK) {
        ESP_LOGW(TAG, "Capture send failed: %s", esp_err_to_name(ret));
    }
    return ret;
}

static const httpd_uri_t uri_capture = {
    .uri      = "/capture",
    .method   = HTTP_GET,
    .handler  = capture_handler,
};

// ── /stream handler ──────────────────────────────────────────────────────────

static esp_err_t stream_handler(httpd_req_t *req)
{
    camera_fb_t *fb   = NULL;
    esp_err_t    res  = ESP_OK;
    char         part_hdr[64];
    size_t       part_hdr_len;

    res = httpd_resp_set_type(req, MJPEG_CONTENT_TYPE);
    if (res != ESP_OK) return res;

    httpd_resp_set_hdr(req, "Access-Control-Allow-Origin", "*");
    httpd_resp_set_hdr(req, "X-Framerate", "20");

    ESP_LOGI(TAG, "Stream client connected");

    while (true) {
        fb = camera_capture();
        if (fb == NULL) {
            ESP_LOGE(TAG, "Frame capture failed during stream");
            res = ESP_FAIL;
            break;
        }

        part_hdr_len = snprintf(part_hdr, sizeof(part_hdr),
                                MJPEG_PART_HDR_FMT, fb->len);

        // Send multipart boundary
        res = httpd_resp_send_chunk(req, MJPEG_BOUNDARY_HDR,
                                   sizeof(MJPEG_BOUNDARY_HDR) - 1);
        if (res != ESP_OK) goto done;

        // Send part header (Content-Type + Content-Length)
        res = httpd_resp_send_chunk(req, part_hdr, part_hdr_len);
        if (res != ESP_OK) goto done;

        // Send JPEG data
        res = httpd_resp_send_chunk(req, (const char *)fb->buf, fb->len);

done:
        esp_camera_fb_return(fb);
        fb = NULL;

        if (res != ESP_OK) {
            // Client disconnected - this is normal, not an error
            ESP_LOGI(TAG, "Stream client disconnected");
            break;
        }

        vTaskDelay(pdMS_TO_TICKS(33)); // ~30fps
    }

    return res;
}

static const httpd_uri_t uri_stream = {
    .uri      = "/stream",
    .method   = HTTP_GET,
    .handler  = stream_handler,
};

// ── Server lifecycle ─────────────────────────────────────────────────────────

esp_err_t http_server_start(void)
{
    httpd_config_t config = HTTPD_DEFAULT_CONFIG();

    // Increase timeouts for long-lived streaming connections
    config.recv_wait_timeout  = 60;
    config.send_wait_timeout  = 60;

    // Larger stack for httpd task (JPEG send uses significant stack)
    config.stack_size         = 8192;

    // Allow two concurrent connections: one stream + one capture
    config.max_open_sockets   = 3;

    ESP_LOGI(TAG, "Starting HTTP server on port %d", config.server_port);

    esp_err_t ret = httpd_start(&s_server, &config);
    if (ret != ESP_OK) {
        ESP_LOGE(TAG, "Failed to start server: %s", esp_err_to_name(ret));
        return ret;
    }

    httpd_register_uri_handler(s_server, &uri_capture);
    httpd_register_uri_handler(s_server, &uri_stream);

    ESP_LOGI(TAG, "Endpoints registered: /capture  /stream");
    return ESP_OK;
}

void http_server_stop(void)
{
    if (s_server != NULL) {
        httpd_stop(s_server);
        s_server = NULL;
        ESP_LOGI(TAG, "HTTP server stopped");
    }
}

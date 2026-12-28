#include "update.h"
#include "keys.h"
#include "ui.h"
#include <WiFi.h>
#include <WiFiManager.h>
#include <esp_http_client.h>
#include <esp_https_ota.h>

extern "C" esp_err_t esp_crt_bundle_attach(void *conf);

static const char *LATEST_URL = "https://github.com/JulienUsson/trakarc/releases/latest";
static const char *DOWNLOAD_URL = "https://github.com/JulienUsson/trakarc/releases/download/";
static const char *PORTAL_SSID = "Trakarc";
static const unsigned long CONNECT_TIMEOUT_MS = 15000;
static const unsigned long PORTAL_TIMEOUT_MS = 300000;
static const int MIN_BATTERY_LEVEL = 20;

const char *firmwareVersion()
{
    return strlen(TRAKARC_VERSION) ? TRAKARC_VERSION : "dev";
}

static bool cancelRequested()
{
    return digitalRead(FRONT_BUTTON_PIN) == LOW;
}

static void showStatus(const char *title, const char *detail, uint16_t color = WHITE)
{
    M5.Lcd.fillScreen(BLACK);
    drawCentered(title, 100, &fonts::FreeSansBold12pt7b, 1, color);
    drawCentered(detail, 135, &fonts::Font2, 1, SILVER);
}

static void showResult(const char *title, const char *detail, uint16_t color)
{
    showStatus(title, detail, color);
    delay(3000);
}

static bool connectSaved()
{
    showStatus("Wi-Fi...", "Pouce : annuler");
    WiFi.begin();
    const unsigned long start = millis();
    while (millis() - start < CONNECT_TIMEOUT_MS && !cancelRequested())
    {
        if (WiFi.status() == WL_CONNECTED)
        {
            return true;
        }
        delay(50);
    }
    return false;
}

static bool connectPortal()
{
    const String password(10000000 + esp_random() % 90000000);
    WiFiManager manager;
    manager.setConfigPortalBlocking(false);
    manager.setConnectTimeout(CONNECT_TIMEOUT_MS / 1000);
    manager.startConfigPortal(PORTAL_SSID, password.c_str());

    M5.Lcd.fillScreen(WHITE);
    M5.Lcd.qrcode((String("WIFI:T:WPA;S:") + PORTAL_SSID + ";P:" + password + ";;").c_str(), 7, 8, 121, 3);
    drawCentered("Scanner avec", 145, &fonts::Font2, 1, BLACK);
    drawCentered("le telephone", 161, &fonts::Font2, 1, BLACK);
    drawCentered(PORTAL_SSID, 185, &fonts::Font2, 1, BLACK);
    drawCentered(password, 201, &fonts::Font2, 1, BLACK);
    drawCentered("Pouce : annuler", 225, &fonts::Font2, 1, DARKGREY);

    const unsigned long start = millis();
    while (millis() - start < PORTAL_TIMEOUT_MS && !cancelRequested())
    {
        manager.process();
        if (WiFi.status() == WL_CONNECTED)
        {
            manager.stopConfigPortal();
            return true;
        }
        delay(5);
    }
    manager.stopConfigPortal();
    return false;
}

static esp_err_t captureLocation(esp_http_client_event_t *event)
{
    if (event->event_id == HTTP_EVENT_ON_HEADER && strcasecmp(event->header_key, "Location") == 0)
    {
        *static_cast<String *>(event->user_data) = event->header_value;
    }
    return ESP_OK;
}

static bool fetchLatestVersion(String &version, String &errorDetail)
{
    String location;
    esp_http_client_config_t config = {};
    config.url = LATEST_URL;
    config.method = HTTP_METHOD_HEAD;
    config.disable_auto_redirect = true;
    config.crt_bundle_attach = esp_crt_bundle_attach;
    config.event_handler = captureLocation;
    config.user_data = &location;
    config.buffer_size = 4096;
    config.timeout_ms = 15000;
    esp_http_client_handle_t client = esp_http_client_init(&config);
    const esp_err_t error = esp_http_client_perform(client);
    const int status = esp_http_client_get_status_code(client);
    esp_http_client_cleanup(client);
    if (status != 302 || location.isEmpty())
    {
        errorDetail = status > 0 ? String("HTTP ") + status : String("Code 0x") + String(error, HEX);
        return false;
    }
    const int tag = location.indexOf("/tag/");
    version = tag < 0 ? "" : location.substring(tag + 5);
    return true;
}

static bool install(const String &version)
{
    const String url = String(DOWNLOAD_URL) + version + "/firmware.bin";
    esp_http_client_config_t http = {};
    http.url = url.c_str();
    http.crt_bundle_attach = esp_crt_bundle_attach;
    http.buffer_size = 4096;
    http.buffer_size_tx = 4096;
    http.timeout_ms = 15000;
    http.keep_alive_enable = true;
    esp_https_ota_config_t config = {};
    config.http_config = &http;

    showStatus(version.c_str(), "Ne pas eteindre");
    M5.Lcd.drawRect(12, 160, SCREEN_WIDTH - 24, 12, WHITE);

    esp_https_ota_handle_t handle = nullptr;
    if (esp_https_ota_begin(&config, &handle) != ESP_OK)
    {
        return false;
    }
    const int size = esp_https_ota_get_image_size(handle);
    esp_err_t error;
    while ((error = esp_https_ota_perform(handle)) == ESP_ERR_HTTPS_OTA_IN_PROGRESS)
    {
        if (size > 0)
        {
            const int width = (int64_t)esp_https_ota_get_image_len_read(handle) * (SCREEN_WIDTH - 28) / size;
            M5.Lcd.fillRect(14, 162, width, 8, GREEN);
        }
    }
    if (error != ESP_OK || !esp_https_ota_is_complete_data_received(handle))
    {
        esp_https_ota_abort(handle);
        return false;
    }
    return esp_https_ota_finish(handle) == ESP_OK;
}

static void updateOverWifi()
{
    WiFi.mode(WIFI_STA);
    if (!connectSaved() && (cancelRequested() || !connectPortal()))
    {
        showResult("Annule", "Wi-Fi non connecte", ORANGE);
        return;
    }

    showStatus("Recherche...", firmwareVersion());
    String latest;
    String errorDetail;
    if (!fetchLatestVersion(latest, errorDetail))
    {
        showResult("Erreur GitHub", errorDetail.c_str(), RED);
        return;
    }
    if (latest.isEmpty())
    {
        showResult("Rien", "Aucune version publiee", ORANGE);
        return;
    }
    if (latest == firmwareVersion())
    {
        showResult("A jour", firmwareVersion(), GREEN);
        return;
    }
    if (!install(latest))
    {
        showResult("Echec", "Version inchangee", RED);
        return;
    }
    showResult("Installe", latest.c_str(), GREEN);
    ESP.restart();
}

void runUpdate()
{
    if (M5.Power.getBatteryLevel() < MIN_BATTERY_LEVEL && M5.Power.isCharging() != M5.Power.is_charging)
    {
        showResult("Batterie", "Brancher l'USB", ORANGE);
        return;
    }
    updateOverWifi();
    WiFi.disconnect(true);
    WiFi.mode(WIFI_OFF);
    while (cancelRequested())
    {
        delay(10);
    }
}

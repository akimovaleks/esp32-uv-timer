#include "web_server.h"
#include "timer.h"
#include "presets.h"
#include "relay.h"
#include "settings.h"
#include <ESPAsyncWebServer.h>
#include <LittleFS.h>
#include <ArduinoJson.h>

static AsyncWebServer _server(80);

static void handleStatus(AsyncWebServerRequest* req) {
    TimerStatus s = Timer::getStatus();
    JsonDocument doc;
    doc["state"] = (s.state == TimerState::RUNNING) ? "running"
                 : (s.state == TimerState::DONE)    ? "done"
                                                     : "ready";
    doc["side"] = (s.side == ExposureSide::BOTTOM) ? "bottom" : "top";
    doc["remaining_ms"] = s.remaining_ms;
    doc["duration_ms"]  = s.duration_ms;
    String out;
    serializeJson(doc, out);
    req->send(200, "application/json", out);
}

static void handleStart(AsyncWebServerRequest* req, uint8_t* data, size_t len, size_t, size_t) {
    JsonDocument doc;
    deserializeJson(doc, data, len);
    String side = doc["side"] | "bottom";
    uint32_t duration = doc["duration"] | 0;
    if (duration == 0 || duration > 60) { req->send(400); return; }
    Timer::start(side == "top" ? ExposureSide::TOP : ExposureSide::BOTTOM, duration);
    req->send(200, "application/json", "{\"ok\":true}");
}

static void handleStop(AsyncWebServerRequest* req) {
    Timer::stop();
    req->send(200, "application/json", "{\"ok\":true}");
}

static void handleGetPresets(AsyncWebServerRequest* req) {
    JsonDocument doc;
    JsonArray arr = doc.to<JsonArray>();
    for (uint8_t i = 0; i < PRESET_COUNT; i++) {
        Preset p = Presets::get(i);
        JsonObject o = arr.add<JsonObject>();
        o["id"]         = i;
        o["name"]       = p.name;
        o["bottom_sec"] = p.bottom_sec;
        o["top_sec"]    = p.top_sec;
    }
    String out;
    serializeJson(doc, out);
    req->send(200, "application/json", out);
}

static void handleSavePreset(AsyncWebServerRequest* req, uint8_t* data, size_t len, size_t, size_t) {
    JsonDocument doc;
    deserializeJson(doc, data, len);
    uint8_t id = doc["id"] | 255;
    if (id >= PRESET_COUNT) { req->send(400); return; }
    Preset p;
    strlcpy(p.name, doc["name"] | "", sizeof(p.name));
    p.bottom_sec = doc["bottom_sec"] | 0;
    p.top_sec    = doc["top_sec"]    | 0;
    Presets::save(id, p);
    req->send(200, "application/json", "{\"ok\":true}");
}

static void handleReset(AsyncWebServerRequest* req) {
    Presets::resetToDefaults();
    req->send(200, "application/json", "{\"ok\":true}");
}

static void handleGetSettings(AsyncWebServerRequest* req) {
    JsonDocument doc;
    doc["relay_pin"] = Relay::getPin();
    String out;
    serializeJson(doc, out);
    req->send(200, "application/json", out);
}

static void handleSaveSettings(AsyncWebServerRequest* req, uint8_t* data, size_t len, size_t, size_t) {
    JsonDocument doc;
    deserializeJson(doc, data, len);
    uint8_t pin = doc["relay_pin"] | 255;
    if (pin > 39) { req->send(400); return; }
    Relay::setPin(pin);
    req->send(200, "application/json", "{\"ok\":true}");
}

void WebServer::init() {
    LittleFS.begin(true);

    _server.serveStatic("/", LittleFS, "/").setDefaultFile("index.html");

    _server.on("/api/status", HTTP_GET, handleStatus);
    _server.on("/api/stop",   HTTP_POST, handleStop);

    _server.on("/api/start", HTTP_POST,
        [](AsyncWebServerRequest* r){},
        nullptr,
        handleStart);

    _server.on("/api/presets", HTTP_GET, handleGetPresets);

    _server.on("/api/presets", HTTP_POST,
        [](AsyncWebServerRequest* r){},
        nullptr,
        handleSavePreset);

    _server.on("/api/reset", HTTP_POST, handleReset);

    _server.on("/api/settings", HTTP_GET, handleGetSettings);

    _server.on("/api/settings", HTTP_POST,
        [](AsyncWebServerRequest* r){},
        nullptr,
        handleSaveSettings);

    _server.begin();
}

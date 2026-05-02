#include <Arduino.h>
#include <esp_task_wdt.h>
#include "relay.h"
#include "timer.h"
#include "presets.h"
#include "wifi_setup.h"
#include "web_server.h"

#define WDT_TIMEOUT_SEC 10

void setup() {
    Relay::init();  // ПЕРВЫМ — реле LOW до всего

    Timer::init();
    Presets::init();
    Serial.begin(115200);
    Serial.println("UV Timer booting...");
    WiFiSetup::init();  // блокирующий вызов — watchdog нельзя включать до него
    WebServer::init();

    // Watchdog только после WiFiManager — он блокирует loop() до 180 сек
    esp_task_wdt_init(WDT_TIMEOUT_SEC, true);
    esp_task_wdt_add(NULL);

    Serial.println("UV Timer ready.");
}

void loop() {
    esp_task_wdt_reset();
    Timer::tick();
    WiFiSetup::loop();
}

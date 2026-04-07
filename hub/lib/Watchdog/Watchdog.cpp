#include "Watchdog.h"
#include "esp_task_wdt.h"

// ✅ đây là nơi duy nhất khởi tạo biến toàn cục
Watchdog wdt;

void Watchdog::begin(uint32_t timeoutSec) {
    timeout = timeoutSec;
    esp_task_wdt_init(timeoutSec, true);
    esp_task_wdt_add(NULL);
    active = true;
}

void Watchdog::feed() {
    if (active) esp_task_wdt_reset();
}

bool Watchdog::isActive() {
    return active;
}

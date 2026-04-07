#ifndef WATCHDOG_H
#define WATCHDOG_H

#include <Arduino.h>

class Watchdog {
public:
    void begin(uint32_t timeoutSec);
    void feed();
    bool isActive(); // ✅ Kiểm tra watchdog đang bật

private:
    bool active = false;
    uint32_t timeout = 0;
};

// ⚠️ Chỉ khai báo extern, KHÔNG khởi tạo ở đây
extern Watchdog wdt;

#endif

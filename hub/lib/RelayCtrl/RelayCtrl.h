#ifndef RELAYCTRL_H
#define RELAYCTRL_H

#include <Arduino.h>

class RelayCtrl {
public:
    void begin(uint8_t pin = 5); // mặc định chân D5
    void openDoorForMs(unsigned long duration);
    bool test(); // ✅ Test relay thực tế (bật 500ms)

private:
    uint8_t relayPin;
};

#endif

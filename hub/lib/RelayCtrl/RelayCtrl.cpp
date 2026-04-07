#include "RelayCtrl.h"

void RelayCtrl::begin(uint8_t pin) {
    relayPin = pin;
    pinMode(relayPin, OUTPUT);
    digitalWrite(relayPin, LOW);
}

void RelayCtrl::openDoorForMs(unsigned long duration) {
    digitalWrite(relayPin, HIGH);
    delay(duration);
    digitalWrite(relayPin, LOW);
}

bool RelayCtrl::test() {
    if (relayPin == 0) return false;
    digitalWrite(relayPin, HIGH);
    delay(500);
    digitalWrite(relayPin, LOW);
    return true;
}

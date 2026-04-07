#ifndef BLECENTRAL_H
#define BLECENTRAL_H

#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEClient.h>

// === UUID định nghĩa cho hệ thống khóa cửa ===
#define UUID_SERVICE_DOOR   "12345678-1234-1234-1234-123456789abc"
#define UUID_CHAR_COMMAND   "abcdefab-cdef-abcd-efab-cdefabcdef12"

class BleCentral {
public:
    void init();              // Khởi tạo BLE hub
    void scanDevices();       // Quét thiết bị BLE
    bool connectToDevice(BLEAddress address);  // Kết nối đến remote
    void loop();              // Duy trì và kiểm tra kết nối

private:
    BLEClient* pClient = nullptr;               // Con trỏ đến client BLE
    BLERemoteCharacteristic* pRemoteChar = nullptr; // Con trỏ đến characteristic trên remote
    unsigned long lastScan = 0;                 // Thời gian quét BLE lần cuối
};

// Đối tượng toàn cục của hub
extern BleCentral bleCentral;

#endif

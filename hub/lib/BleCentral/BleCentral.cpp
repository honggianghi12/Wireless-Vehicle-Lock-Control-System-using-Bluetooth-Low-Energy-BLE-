#include "BleCentral.h"
#include "AES128Decryptor.h"

// Hàm callback bên main.cpp
extern void onEncryptedNotification(const std::string &data, BLEAddress address);

static BLEScan* pBLEScan = nullptr;

// === Lớp callback BLE riêng biệt ===
class MyClientCallbacks : public BLEClientCallbacks {
    void onConnect(BLEClient* pClient) override {
        Serial.println("[BLE] ✅ Đã kết nối tới remote.");
    }
    void onDisconnect(BLEClient* pClient) override {
        Serial.println("[BLE] ⚠️ Remote đã ngắt kết nối.");
    }
};

// === Callback khi nhận notify từ remote ===
static void notifyCallback(BLERemoteCharacteristic* pChar, uint8_t* pData, size_t length, bool isNotify) {
    std::string encryptedData((char*)pData, length);
    BLEAddress address = pChar->getRemoteService()->getClient()->getPeerAddress();
    onEncryptedNotification(encryptedData, address);
}

// === Khởi tạo BLE ===
void BleCentral::init() {
    BLEDevice::init("ESP32_HUB");
    pBLEScan = BLEDevice::getScan();
    pBLEScan->setActiveScan(true);
    Serial.println("[BLE] Hub BLE sẵn sàng.");
}

// === Quét thiết bị BLE có service hợp lệ ===
void BleCentral::scanDevices() {
    Serial.println("[BLE] Đang quét thiết bị BLE...");
    BLEScanResults results = pBLEScan->start(5, false);

    for (int i = 0; i < results.getCount(); i++) {
        BLEAdvertisedDevice dev = results.getDevice(i);
        if (dev.haveServiceUUID() && dev.isAdvertisingService(BLEUUID(UUID_SERVICE_DOOR))) {
            Serial.printf("[BLE] 🔗 Remote tìm thấy: %s\n", dev.getAddress().toString().c_str());
            connectToDevice(dev.getAddress());
            pBLEScan->clearResults();
            return;
        }
    }
    pBLEScan->clearResults();
    Serial.println("[BLE] ❌ Không tìm thấy remote hợp lệ!");
}

// === Kết nối đến remote ===
bool BleCentral::connectToDevice(BLEAddress address) {
    // Xóa client cũ nếu có
    if (pClient) {
        delete pClient;
        pClient = nullptr;
        pRemoteChar = nullptr;
    }

    pClient = BLEDevice::createClient();
    pClient->setClientCallbacks(new MyClientCallbacks());

    Serial.println("[BLE] Đang kết nối tới remote...");

    if (!pClient->connect(address)) {
        Serial.println("[BLE] ❌ Kết nối thất bại!");
        return false;
    }

    BLERemoteService* pService = pClient->getService(BLEUUID(UUID_SERVICE_DOOR));
    if (!pService) {
        Serial.println("[BLE] ❌ Không tìm thấy service!");
        pClient->disconnect();
        return false;
    }

    pRemoteChar = pService->getCharacteristic(BLEUUID(UUID_CHAR_COMMAND));
    if (!pRemoteChar) {
        Serial.println("[BLE] ❌ Không tìm thấy characteristic!");
        pClient->disconnect();
        return false;
    }

    if (pRemoteChar->canNotify()) {
        pRemoteChar->registerForNotify(notifyCallback);
        Serial.println("[BLE] ✅ Đăng ký notify thành công!");
    }

    Serial.println("[BLE] ✅ Đã kết nối và sẵn sàng nhận dữ liệu.");
    return true;
}

// === Vòng lặp chính của BLE Central ===
void BleCentral::loop() {
    if (pClient && !pClient->isConnected()) {
        Serial.println("[BLE] ⚠️ Mất kết nối, đang thử kết nối lại...");
        delete pClient;
        pClient = nullptr;
        pRemoteChar = nullptr;
        delay(500);
        scanDevices();
        return;
    }

    if (!pClient && millis() - lastScan > 10000) {
        lastScan = millis();
        scanDevices();
    }
}

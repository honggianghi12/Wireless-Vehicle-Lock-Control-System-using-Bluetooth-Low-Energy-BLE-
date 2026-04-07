#include <Arduino.h>
#include <BLEDevice.h>
#include "BleCentral.h"
#include "AES128Decryptor.h"
#include "RelayCtrl.h"
#include "MacStorage.h"
#include "Watchdog.h"

// ==== AES Key (16 bytes) ====
// ⚠️ Phải trùng với key bên remote
const unsigned char aesKey[16] = {
  'a','b','c','d','e','f','g','h',
  'i','j','k','l','m','n','o','p'
};

// ==== Global objects ====
BleCentral bleCentral;
AES128Decryptor aes(aesKey);
RelayCtrl relay;
MacStorage macStorage;

// ===== Prototype =====
void onEncryptedNotification(const std::string &encryptedData, BLEAddress address);

void setup() {
  Serial.begin(115200);
  delay(2000);
  Serial.println("\n=== ESP32 HUB BLE Door Lock ===");
  Serial.println("[INFO] Đang khởi động hệ thống...");

  // --- Khởi tạo ---
  BLEDevice::init("ESP32_HUB");
  relay.begin();
  macStorage.begin("macs");
  bleCentral.init();
  wdt.begin(20);   // ✅ 5s watchdog chống treo

  Serial.println("[INFO] Bắt đầu quét BLE...");
  bleCentral.scanDevices();
}

void loop() {
  wdt.feed();         // ✅ reset watchdog
  bleCentral.loop();  // ✅ tự reconnect BLE
  delay(100);
}

// ==========================================================
// ========== CALLBACK: khi nhận dữ liệu BLE mã hóa ==========
void onEncryptedNotification(const std::string &encryptedData, BLEAddress address) {
  String mac = String(address.toString().c_str());
  Serial.println("[BLE] Nhận dữ liệu từ: " + mac);

  // === Giải mã AES 16 byte ===
  uint8_t decrypted[16] = {0};
  uint8_t encrypted[16] = {0};
  size_t len = std::min(encryptedData.size(), size_t(16));
  memcpy(encrypted, encryptedData.data(), len);

  if (aes.decryptBlock(encrypted, decrypted)) {
    String decryptedStr = String((char*)decrypted);
    Serial.println("[BLE] Giải mã AES: " + decryptedStr);

    if (decryptedStr.startsWith("OPEN")) {
      relay.openDoorForMs(2000);
      Serial.println("[RELAY] ✅ Cửa mở trong 2 giây.");
    } else {
      Serial.println("[BLE] ⚠️ Dữ liệu không hợp lệ!");
    }
  } else {
    Serial.println("[LỖI] Giải mã AES thất bại!");
  }
}

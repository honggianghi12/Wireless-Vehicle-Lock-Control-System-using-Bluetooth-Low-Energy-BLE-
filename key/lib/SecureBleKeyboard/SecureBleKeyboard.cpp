#include "SecureBleKeyboard.h"

// ==============================
// Khởi tạo/ Hủy bỏ đối tượng
// ==============================
SecureBleKeyboard::SecureBleKeyboard(std::string deviceName,// Khởi tạo đối tượng
                                     std::string deviceManufacturer,
                                     uint8_t batteryLevel)
{
    this->deviceName = deviceName;
    this->deviceManufacturer = deviceManufacturer;
    this->batteryLevel = batteryLevel;

    this->encryptor = nullptr;
    this->fsm = new ButtonFSM();
    this->connectionStatus = new BleConnectionStatus();
    this->bleStarted = false;
    this->creatingServer = false;

    this->pServer = nullptr;
    this->pService = nullptr;
    this->pCommandChar = nullptr;
}

SecureBleKeyboard::~SecureBleKeyboard()// Hủy bỏ đối tượng
{
    delete fsm;
    delete connectionStatus;
    delete encryptor;
}

// ==============================
// kết nối/ko kết nối?
// ==============================
bool SecureBleKeyboard::isConnected() const
{
    return connectionStatus ? connectionStatus->connected : false;
}

void SecureBleKeyboard::setConnected(bool status)
{
    if (connectionStatus)
        connectionStatus->connected = status;
}

// ==============================
// Begin
// ==============================
void SecureBleKeyboard::begin(const unsigned char *aesKey)
{
    this->encryptor = new AES128Encryptor(aesKey);
    this->fsm->begin();
    Serial.println("SecureBleKeyboard initialized. Hold button to start BLE advertising.");
}

// ==============================
// Update
// ==============================
void SecureBleKeyboard::update()
{
    this->fsm->update();
    FSMState state = fsm->getCurrentState();
    
    if (state == STATE_SLEEP_IDLE && bleStarted)
        stopAdvertising();
        // Nếu FSM đang CONNECTED mà quá thời gian không hoạt động -> ngắt BLE
       if (fsm->getCurrentState() == STATE_SLEEP_IDLE && isConnected())
    {
        // kiểm tra inactivity
        if (millis() - fsm->getLastActivityTime() > 10000) // 10s
        {
            Serial.println("Inactivity timeout: disconnecting BLE...");
              if (pServer && connId != 0xFFFF)
        {
            pServer->disconnect(connId);
            connId = 0xFFFF;
        }
            setConnected(false);
            stopAdvertising();
            fsm->handleBLEEvent(false); // cho FSM biết đã disconnect
            pCommandChar = nullptr;
        }
    }
    if (!bleStarted && !creatingServer && state == STATE_WAIT_CONNECT)
    {
        creatingServer = true;
        xTaskCreate(this->taskServer, "BLE_Server_Task", 20000, (void *)this, 5, NULL);
        Serial.println(" BLE advertising task started.");
    }

    if (fsm->shouldSendKey() && isConnected()){
        sendEncryptedCommand("OPEN_DOOR_ESP32!");
        fsm->setShouldSendKey(false);
        isSending = true;}
    if (!fsm->shouldSendKey()) {
        isSending = false;
    }
}

// ==============================
// Gửi key mở cửa dc mã hóa
// ==============================
void SecureBleKeyboard::sendEncryptedCommand(const String &command)
{
    if (!isConnected())
    {
        Serial.println(" BLE not connected — cannot send command.");
        return;
    }

    if (!encryptor)
    {
        Serial.println(" Encryptor not initialized!");
        return;
    }
    isSending = true; // đánh dấu đã gửi
    // String encrypted = encryptor->encryptToString(command);
    // Serial.print(" Sending encrypted command: ");
    // Serial.println(encrypted);

    // pCommandChar->setValue((uint8_t *)encrypted.c_str(), encrypted.length());
    // pCommandChar->notify();
        // --- Chuẩn bị dữ liệu đầu vào 16 byte ---
    unsigned char input[16] = {0};
    int len = command.length();
    if (len > 16)
        len = 16;
    for (int i = 0; i < len; i++)
        input[i] = command[i];

    // --- Mã hóa AES ECB ---
    unsigned char encrypted[16];
    encryptor->encrypt(input, encrypted);

    // --- Gửi dữ liệu nhị phân 16 byte ---
    pCommandChar->setValue(encrypted, 16);
    pCommandChar->notify();

    // --- In ra Serial để debug (hiển thị HEX) ---
    Serial.print("Sending encrypted raw bytes: ");
    for (int i = 0; i < 16; i++)
    {
        if (encrypted[i] < 16) Serial.print("0");
        Serial.print(encrypted[i], HEX);
    }
    Serial.println();
}

// ==============================
// Nhấn nút
// ==============================
void SecureBleKeyboard::handleButtonPress(bool pressed)
{
    if (fsm)
        fsm->handleButtonPress(pressed);
}

void SecureBleKeyboard::handleAck(bool received)
{
    if (fsm)
        fsm->handleAck(received);
}

// ==============================
// Tạo BLE server
// ==============================
void SecureBleKeyboard::taskServer(void *pvParameter)
{
    SecureBleKeyboard *bleKeyboard = (SecureBleKeyboard *)pvParameter;

    BLEDevice::init(bleKeyboard->deviceName);
    bleKeyboard->pServer = BLEDevice::createServer();
    bleKeyboard->pServer->setCallbacks(new MyServerCallbacks(bleKeyboard));

    bleKeyboard->pService = bleKeyboard->pServer->createService(UUID_SERVICE_DOOR);
    bleKeyboard->pCommandChar = bleKeyboard->pService->createCharacteristic(
        UUID_CHAR_COMMAND,
        BLECharacteristic::PROPERTY_NOTIFY | BLECharacteristic::PROPERTY_WRITE);
    bleKeyboard->pCommandChar->setCallbacks(new CommandCallback(bleKeyboard));
    // gán characteristic vào connectionStatus để set notifications
    bleKeyboard->connectionStatus->setInputKeyboard(bleKeyboard->pCommandChar);
    //bleKeyboard->pServer->setCallbacks(bleKeyboard->connectionStatus);
    bleKeyboard->pService->start();
    BLEAdvertising *pAdvertising = bleKeyboard->pServer->getAdvertising();
    pAdvertising->addServiceUUID(UUID_SERVICE_DOOR);
    pAdvertising->start();
    delay(2000); // mới thêm
    bleKeyboard->bleStarted = true;
    bleKeyboard->creatingServer = false;

    Serial.println(" BLE Command Service Advertising started!");
    // vTaskDelay(portMAX_DELAY);
    while (true)
    {
        vTaskDelay(1000 / portTICK_PERIOD_MS); // mới thêm
    }
}

// ==============================
// Quảng bá
// ==============================
void SecureBleKeyboard::startAdvertising()
{
    if (pServer)
    {
        BLEAdvertising *pAdvertising = pServer->getAdvertising();
        if (pAdvertising)
        {
            pAdvertising->start();
            bleStarted = true;
            Serial.println(" BLE advertising started!");
        }
    }
}

void SecureBleKeyboard::stopAdvertising()
{
    if (pServer)
    {
        BLEAdvertising *pAdvertising = pServer->getAdvertising();
        if (pAdvertising)
        {
            pAdvertising->stop();
            Serial.println(" BLE advertising stopped due to timeout or idle state.");
        }
    }
    bleStarted = false;
}

#include "ButtonFSM.h"

ButtonFSM::ButtonFSM() : currentState(STATE_SLEEP_IDLE), stateStartTime(0),
                         pressStartTime(0), buttonPressed(false), lastActivityTime(0)
{
}

void ButtonFSM::begin()
{
    changeState(STATE_SLEEP_IDLE);
}

void ButtonFSM::changeState(FSMState newState)
{
    currentState = newState;
    stateStartTime = millis();

    Serial.print("State changed to: ");
    switch (currentState)
    {
    case STATE_SLEEP_IDLE:
        Serial.println("SLEEP/IDLE");
        break;
    case STATE_WAIT_CONNECT:
        Serial.println("WAIT_CONNECT");
        break;
    case STATE_CONNECTED:
        Serial.println("CONNECTED");
        break;
    case STATE_SEND_KEY:
        Serial.println("SEND_KEY");
        break;
    }
}

void ButtonFSM::update()
{
    unsigned long currentTime = millis();

    switch (currentState)
    {
    case STATE_WAIT_CONNECT:
        if (currentTime - stateStartTime > CONNECT_TIMEOUT)
        {
            handleEvent(EVENT_TIMEOUT);
        }
        break;
    case STATE_CONNECTED:
        // Kiểm tra 10s không hoạt động -> tự ngắt
        if (currentTime - lastActivityTime > INACTIVITY_TIMEOUT)
        {
            Serial.println("Inactivity timeout");
            handleEvent(EVENT_BLE_FAIL); // hoặc tạo EVENT_INACTIVITY nếu muốn
        }
        break;

    case STATE_SEND_KEY:
        if (currentTime - stateStartTime > ACK_TIMEOUT)
        {
            Serial.println("Inactivity timeout");
            handleEvent(EVENT_TIMEOUT);
        }
        break;

    default:
        break;
    }
}

void ButtonFSM::handleButtonPress(bool pressed)
{
    if (pressed && !buttonPressed)
    {
        pressStartTime = millis();
        buttonPressed = true;
        lastActivityTime = millis();
    }
    else if (!pressed && buttonPressed)
    {
        unsigned long pressDuration = millis() - pressStartTime;
        buttonPressed = false;
        lastActivityTime = millis(); 
        if (pressDuration < LONG_PRESS_TIME)
        {
            handleEvent(EVENT_SHORT_PRESS);
        }
        else
        {
            handleEvent(EVENT_LONG_PRESS);
        }
    }
}

void ButtonFSM::handleBLEEvent(bool connected)
{
    lastActivityTime = millis();
    if (connected)
    {
        handleEvent(EVENT_HUB_CONNECT);
    }
    else
    {
        handleEvent(EVENT_BLE_FAIL);
    }
}

void ButtonFSM::handleAck(bool received)
{
    lastActivityTime = millis();
    if (received)
    {
        handleEvent(EVENT_ACK_OK);
    }
    else
    {
        handleEvent(EVENT_TIMEOUT);
    }
}

void ButtonFSM::handleEvent(ButtonEvent event)
{
    Serial.print("Handling event: ");
    switch (event)
    {
    case EVENT_NONE:
        Serial.println("NONE");
        break;
    case EVENT_SHORT_PRESS:
        Serial.println("SHORT_PRESS");
        break;
    case EVENT_LONG_PRESS:
        Serial.println("LONG_PRESS");
        break;
    case EVENT_BLE_OK:
        Serial.println("BLE_OK");
        break;
    case EVENT_BLE_FAIL:
        Serial.println("BLE_FAIL");
        break;
    case EVENT_HUB_CONNECT:
        Serial.println("HUB_CONNECT");
        break;
    case EVENT_ACK_OK:
        Serial.println("ACK_OK");
        break;
    case EVENT_TIMEOUT:
        Serial.println("TIMEOUT");
        break;
    }

    switch (currentState)
    {
    case STATE_SLEEP_IDLE:
        if (event == EVENT_LONG_PRESS)
        {
            changeState(STATE_WAIT_CONNECT);
        }
        break;

    case STATE_WAIT_CONNECT:
        if (event == EVENT_HUB_CONNECT)
        {
            changeState(STATE_CONNECTED);
            sendKeyFlag = false;
        }
        else if (event == EVENT_TIMEOUT || event == EVENT_BLE_FAIL)
        {
            changeState(STATE_SLEEP_IDLE);
        }
        break;

    case STATE_CONNECTED:
        if (event == EVENT_SHORT_PRESS)
        {
            sendKeyFlag = true;
            changeState(STATE_SEND_KEY);
        }
        else if (event == EVENT_BLE_FAIL)
        {
            changeState(STATE_SLEEP_IDLE);
        }
        break;

    case STATE_SEND_KEY:
        if (event == EVENT_ACK_OK)
        {
            sendKeyFlag = false;  //mới thêm
            changeState(STATE_SLEEP_IDLE); // thay cho STATE_CONNECTED
        } 
        else if (event == EVENT_TIMEOUT)
        {
            sendKeyFlag = false;  
            changeState(STATE_SLEEP_IDLE);
        }
        break;
    }
}
void ButtonFSM::setShouldSendKey(bool val) {
    this->sendKeyFlag = val;
}
unsigned long ButtonFSM::getLastActivityTime() const {
    return lastActivityTime;
}

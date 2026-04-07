#include <Arduino.h>
#include "SecureBleKeyboard.h"

//const unsigned char aesKey[16] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16}; // này là mã khóa, dùng để mã hóa và giải mã
char aesKey[] = "abcdefghijklmnop";
SecureBleKeyboard bleKeyboard;
const int BUTTON_PIN = 17;

void setup()
{
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  Serial.println("Starting Secure BLE Keyboard...");
  delay(1000);

  bleKeyboard.begin((unsigned char*)aesKey);
}

void loop()
{
  bool buttonPressed = (digitalRead(BUTTON_PIN) == LOW);
  bleKeyboard.handleButtonPress(buttonPressed);
  bleKeyboard.update();
  delay(50);
}
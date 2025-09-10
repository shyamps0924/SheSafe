#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

#define BUTTON_PIN 0  // Adjust to your actual button pin

// BLE UUIDs
#define SERVICE_UUID        "12345678-1234-1234-1234-1234567890ab"
#define CHARACTERISTIC_UUID "87654321-4321-4321-4321-ba0987654321"

BLECharacteristic *pCharacteristic;
bool deviceConnected = false;

unsigned long lastPress = 0;
int pressCount = 0;
unsigned long pressWindow = 600; // ms window for double press

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  // BLE init
  BLEDevice::init("SheSafe-Bangle");
  BLEServer *pServer = BLEDevice::createServer();
  BLEService *pService = pServer->createService(SERVICE_UUID);

  pCharacteristic = pService->createCharacteristic(
    CHARACTERISTIC_UUID,
    BLECharacteristic::PROPERTY_NOTIFY
  );

  pService->start();
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  BLEDevice::startAdvertising();

  Serial.println("BLE ready. Waiting for connection...");
}

void sendAlert(String msg) {
  if (pCharacteristic) {
    pCharacteristic->setValue(msg.c_str());
    pCharacteristic->notify();
    Serial.println("Sent over BLE: " + msg);
  }
}

void loop() {
  // Double press logic
  if (digitalRead(BUTTON_PIN) == LOW) {
    if (millis() - lastPress < pressWindow) {
      pressCount++;
    } else {
      pressCount = 1;
    }
    lastPress = millis();
    delay(200); // debounce
  }

  if (pressCount == 2) {
    sendAlert("SOS Triggered");
    pressCount = 0;
  }
}

#include <BLE2902.h>
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <CodeCell.h>

CodeCell myCodeCell;
bool device_connected = false;

#define SERVICE_UUID      "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CONFIG_CHAR_UUID  "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define COMMAND_CHAR_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a9"
#define DATA_CHAR_UUID    "beb5483e-36e1-4688-b7f5-ea07361b26aa"

BLECharacteristic *pDataChar = NULL;

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer *pServer) {
    device_connected = true;
  }
  void onDisconnect(BLEServer *pServer) {
    device_connected = false;
    BLEDevice::startAdvertising();
  }
};

// We keep dummy characteristics so the iOS app's characteristic discovery doesn't fail
class DummyCallbacks : public BLECharacteristicCallbacks {
  void onWrite(BLECharacteristic *pChar) {
    // Ignore all iOS commands, we just stream 100Hz constantly
  }
};

#pragma pack(push, 1)
struct SensorPayload {
  uint32_t timestamp;
  float acc[3];
  float gyro[3];
  float mag[3];
  float rpy[3];
};
#pragma pack(pop)

void setup() {
  Serial.begin(115200);
  
  // Initialize all motion sensors
  myCodeCell.Init(MOTION_STATE + MOTION_ACCELEROMETER + MOTION_GYRO + 
                  MOTION_MAGNETOMETER + MOTION_ROTATION);
  
  BLEDevice::init("CodeCell");
  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());
  BLEService *pService = pServer->createService(SERVICE_UUID);

  // Config (Ignored)
  BLECharacteristic *pConfig = pService->createCharacteristic(
      CONFIG_CHAR_UUID, BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE);
  pConfig->setCallbacks(new DummyCallbacks());

  // Command (Ignored)
  BLECharacteristic *pCmd = pService->createCharacteristic(
      COMMAND_CHAR_UUID, BLECharacteristic::PROPERTY_WRITE);
  pCmd->setCallbacks(new DummyCallbacks());

  // Data (Notify)
  pDataChar = pService->createCharacteristic(
      DATA_CHAR_UUID, BLECharacteristic::PROPERTY_NOTIFY);
  pDataChar->addDescriptor(new BLE2902());

  pService->start();
  
  BLEAdvertising *pAdv = BLEDevice::getAdvertising();
  pAdv->addServiceUUID(SERVICE_UUID);
  pAdv->setScanResponse(true);
  
  // Fast BLE connection intervals
  pAdv->setMinPreferred(0x06);  // 7.5 ms
  pAdv->setMaxPreferred(0x12);  // 22.5 ms
  BLEDevice::startAdvertising();
}

void loop() {
  if (device_connected) {
    // Poll the sensor at 100 Hz
    if (myCodeCell.Run(100)) {
      SensorPayload payload = {0};
      payload.timestamp = millis();

      myCodeCell.Motion_AccelerometerRead(payload.acc[0], payload.acc[1], payload.acc[2]);
      myCodeCell.Motion_GyroRead(payload.gyro[0], payload.gyro[1], payload.gyro[2]);
      myCodeCell.Motion_MagnetometerRead(payload.mag[0], payload.mag[1], payload.mag[2]);
      myCodeCell.Motion_RotationRead(payload.rpy[0], payload.rpy[1], payload.rpy[2]);

      pDataChar->setValue((uint8_t *)&payload, sizeof(SensorPayload));
      pDataChar->notify(); 
    }
  }
  
  // Minimal RTOS yield (1 millisecond)
  // Absolutely REQUIRED on ESP32 so the background Bluetooth task can run!
  delay(1);
}

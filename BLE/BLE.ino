#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>

#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define HUMIDITY_CHARACTERISTIC_UUID "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define LIGHT_CHARACTERISTIC_UUID "4709c273-2c1f-4b41-a813-e422aa0d6ecf"

BLECharacteristic *pCharacteristicHumidity;
BLECharacteristic *pCharacteristicLight;
BLEServer* pServer = nullptr;
BLEAdvertising* pAdvertising = nullptr;

class MyServerCallbacks : public BLEServerCallbacks {
  void onConnect(BLEServer* pServer) override{
  }

  void onDisconnect(BLEServer* pServer) override {
    delay(200);
    pAdvertising->start();
  }
};

void setup() {
  Serial.begin(115200);

  BLEDevice::init("ESP32_HUMIDITY_LIGHT");
  BLEServer *pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());
  BLEService *pService = pServer->createService(SERVICE_UUID);

  pCharacteristicHumidity = pService->createCharacteristic(
                      HUMIDITY_CHARACTERISTIC_UUID,
                      BLECharacteristic::PROPERTY_READ |
                      BLECharacteristic::PROPERTY_WRITE |
                      BLECharacteristic::PROPERTY_NOTIFY  // Enable notification
                    );

  pCharacteristicLight = pService->createCharacteristic(
                    LIGHT_CHARACTERISTIC_UUID,
                    BLECharacteristic::PROPERTY_READ |
                    BLECharacteristic::PROPERTY_WRITE |
                    BLECharacteristic::PROPERTY_NOTIFY  // Enable notification
                  );

  pCharacteristicHumidity->setValue("Initial");
  pCharacteristicLight->setValue("Initial");
  pService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);
  pAdvertising->setMinPreferred(0x12);
  BLEDevice::startAdvertising();

  Serial.println("BLE service and characteristic started!");
}

void loop() {
  static int counter = 0;
  int dryLevel = 3060;
  int wetLevel = 1480;
  float sensorHumidityValue = analogRead(A0); 
  int percentageLevel = ((dryLevel - sensorHumidityValue)/wetLevel) * 100;
  percentageLevel = constrain(percentageLevel, 0.0, 100.0);
  String messageHumidity = String(percentageLevel) + "%";
  pCharacteristicHumidity->setValue(messageHumidity.c_str());     
  pCharacteristicHumidity->notify();                      

  Serial.println("Broadcasting: " + messageHumidity);
  delay(2000);

  int voltageOfuC = 5;
  int sensorLightValue = analogRead(A1);
  // float volts = sensorLightValue * voltageOfuC / 1024;
  // float amps = volts / 10000;
  // float microamps = amps * 1000000;
  // float lux = microamps * 2;
  int footcandles = sensorLightValue / 10.764;
  String messageLight = String(footcandles);
  pCharacteristicLight->setValue(messageLight.c_str());     
  pCharacteristicLight->notify();                      


  Serial.println("Broadcasting: " + messageLight);
  delay(2000);
}

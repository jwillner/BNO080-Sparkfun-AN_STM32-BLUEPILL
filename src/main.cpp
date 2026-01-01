#include <Arduino.h>
#include <Wire.h>
#include <SparkFun_BNO080_Arduino_Library.h>

BNO080 bno;

// ---------- I2C Bus Recovery (robust gegen hängenden Bus) ----------
static void i2cRecover() {
  pinMode(PB6, OUTPUT_OPEN_DRAIN); // SCL
  pinMode(PB7, INPUT_PULLUP);      // SDA
  for (int i = 0; i < 9; i++) {
    digitalWrite(PB6, HIGH); delayMicroseconds(5);
    digitalWrite(PB6, LOW);  delayMicroseconds(5);
  }
  pinMode(PB6, INPUT_PULLUP);
}

// ---------- Quaternion → Euler ----------
void printEuler() {
  float qw = bno.getQuatReal();
  float qx = bno.getQuatI();
  float qy = bno.getQuatJ();
  float qz = bno.getQuatK();

  float yaw   = atan2(2.0f * (qx*qy + qw*qz),
                      qw*qw + qx*qx - qy*qy - qz*qz);
  float pitch = -asin(2.0f * (qx*qz - qw*qy));
  float roll  = atan2(2.0f * (qw*qx + qy*qz),
                      qw*qw - qx*qx - qy*qy + qz*qz);

  Serial.print("YPR [deg]: ");
  Serial.print(yaw   * 180.0 / PI, 1); Serial.print(", ");
  Serial.print(pitch * 180.0 / PI, 1); Serial.print(", ");
  Serial.println(roll * 180.0 / PI, 1);
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n=== STM32 Blue Pill + SparkFun BNO080 ===");

  // ---------- I2C ----------
  i2cRecover();
  Wire.setSDA(PB7);   // Blue Pill I2C1 SDA
  Wire.setSCL(PB6);   // Blue Pill I2C1 SCL
  Wire.begin();
  Wire.setClock(100000); // 100 kHz stabil
  delay(200);

  // ---------- BNO080 ----------
  Serial.println("Init BNO080 @ 0x4B ...");
  if (!bno.begin(0x4B, Wire)) {
    Serial.println("❌ BNO080 init failed");
    while (1) {
      Serial.println("still alive (init failed)");
      delay(1000);
    }
  }

  Serial.println("✅ BNO080 init OK");

  // Rotation Vector (Quaternion) @ 50 ms
  bno.enableRotationVector(50);

  Serial.println("Streaming data...");
}

void loop() {
  static uint32_t heartbeat = 0;

  // ---------- Heartbeat ----------
  if (millis() - heartbeat >= 1000) {
    heartbeat = millis();
    Serial.println("tick");
  }

  // ---------- Sensor Data ----------
  if (bno.dataAvailable()) {
    Serial.print("Quat: ");
    Serial.print(bno.getQuatReal(), 6); Serial.print(", ");
    Serial.print(bno.getQuatI(),    6); Serial.print(", ");
    Serial.print(bno.getQuatJ(),    6); Serial.print(", ");
    Serial.println(bno.getQuatK(),  6);

    printEuler();
  }
}
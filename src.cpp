#include <Arduino.h>
#include <U8g2lib.h>
#include <Wire.h>

// Heltec WiFi LoRa 32 V3 built-in OLED pins
#define OLED_VEXT 36  // LOW = OLED power ON
#define OLED_SDA  17
#define OLED_SCL  18
#define OLED_RST  21

// External I2C bus for AHT20+BMP280 & VL53L0/1XV2
#define SENSOR_SDA 41
#define SENSOR_SCL 42

// Door/flap reed sensor (PIC MS-332-3 + M04 magnet)
#define REED_PIN 4
#define LED_PIN  35   // Built-in white LED

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, OLED_RST, OLED_SCL, OLED_SDA);

unsigned long lastI2CScan = 0;
String i2cFound = "scanning...";
int i2cCount = 0;

void scanI2C() {
  String found = "";
  int count = 0;

  for (byte addr = 1; addr < 127; addr++) {
    Wire1.beginTransmission(addr);
    if (Wire1.endTransmission() == 0) {
      char hexAddr[8];
      snprintf(hexAddr, sizeof(hexAddr), "0x%02X ", addr);
      found += hexAddr;
      count++;
    }
  }

  i2cCount = count;
  i2cFound = (count == 0) ? "NONE" : found;
}

void setup() {
  Serial.begin(115200);
  pinMode(REED_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);

  // Power on built-in OLED
  pinMode(OLED_VEXT, OUTPUT);
  digitalWrite(OLED_VEXT, LOW);
  delay(100);
  u8g2.begin();

  // Initialize external I2C bus for sensors
  Wire1.begin(SENSOR_SDA, SENSOR_SCL);
  scanI2C();

  Serial.println("=== Smart Mailbox - Team 5 Sensor Test Ready ===");
}

void loop() {
  // Continuously read reed switch (LOW = magnet near / CLOSED)
  int rawReed = digitalRead(REED_PIN);
  bool isClosed = (rawReed == LOW);
  digitalWrite(LED_PIN, isClosed ? LOW : HIGH);

  // Rescan external I2C bus every 2 seconds
  if (millis() - lastI2CScan >= 2000) {
    lastI2CScan = millis();
    scanI2C();

    Serial.print("Magnet: ");
    Serial.print(isClosed ? "CLOSED" : "OPEN");
    Serial.print(" | I2C Found: ");
    Serial.print(i2cCount);
    Serial.print(" -> ");
    Serial.println(i2cFound);
  }

  // Update built-in OLED display
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_ncenB08_tr);
  u8g2.drawStr(0, 12, "Mailbox Sensor Check");
  u8g2.drawLine(0, 15, 128, 15);

  char line1[32];
  snprintf(line1, sizeof(line1), "Magnet: %s (P4:%d)", isClosed ? "CLOSED" : "OPEN", rawReed);
  u8g2.drawStr(0, 31, line1);

  char line2[32];
  snprintf(line2, sizeof(line2), "I2C Found: %d", i2cCount);
  u8g2.drawStr(0, 47, line2);

  u8g2.drawStr(0, 62, i2cFound.c_str());
  u8g2.sendBuffer();

  delay(100);
}

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUZZER, OUTPUT);

  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("Smart Kiosk Test");
  lcd.setCursor(0, 1);
  lcd.print("LCD & Buzzer OK!");

  // Test coi keu 1 tieng bip
  if (USE_ACTIVE_BUZZER) {
    digitalWrite(PIN_BUZZER, HIGH);
    delay(200);
    digitalWrite(PIN_BUZZER, LOW);
  } else {
    tone(PIN_BUZZER, 2000, 200);
  }

  Serial.println("Khoi dong thanh cong!");
}

void loop() {
}
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "config.h"
#include "button_logic.h"
#include "timer_logic.h"

LiquidCrystal_I2C lcd(0x27, 16, 2);
bool wasCooldown = false;

void showReady() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Moi danh gia:");
  lcd.setCursor(0, 1);
  lcd.print("TOT | KHA | TE");
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();

  buttonsInit();
  timerInit();
  showReady();
  Serial.println("Test Buoc 3 san sang!");
}

void loop() {
  timerUpdate();
  ButtonEvent evt = buttonsUpdate();

  // Khi vua het 3s khoa spam -> quay lai man hinh cho
  if (wasCooldown && !timerIsCooldownActive()) {
    wasCooldown = false;
    showReady();
    Serial.println("-> Mo khoa, san sang nhan luot moi");
  }

  if (evt == BTN_ADMIN_COMBO) {
    timerStartBuzzer(300);
    Serial.println("[OK] Kich hoat to hop ADMIN (TOT + TE 3s)!");
    lcd.clear();
    lcd.print("ADMIN TRIGGERED!");
    return;
  }

  if (evt == BTN_RESET_HOLD) {
    timerStartBuzzer(300);
    Serial.println("[OK] Giu nut TE 3s (Reset)!");
    return;
  }

  // Neu dang khoa spam 3s thi bo qua cac nut danh gia
  if (timerIsCooldownActive()) {
    if (evt == BTN_GOOD_CLICK || evt == BTN_OK_CLICK || evt == BTN_BAD_CLICK) {
      Serial.println("[CHAN] Dang khoa spam 3s!");
    }
    return;
  }

  if (evt == BTN_GOOD_CLICK || evt == BTN_OK_CLICK || evt == BTN_BAD_CLICK) {
    const char* label = (evt == BTN_GOOD_CLICK) ? "TOT" : (evt == BTN_OK_CLICK ? "KHA" : "TE");
    Serial.print("Ghi nhan: ");
    Serial.println(label);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Cam on quy khach");
    lcd.setCursor(0, 1);
    lcd.print("Da chon: ");
    lcd.print(label);

    timerStartBuzzer(BUZZER_BEEP_MS);
    timerStartCooldown();
    wasCooldown = true;
  }
}
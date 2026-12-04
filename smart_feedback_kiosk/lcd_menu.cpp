#include "lcd_menu.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C* lcd = nullptr;

// Tu dong do dia chi I2C (0x27 hoac 0x3F) de khong bi trang man hinh khi lap mach that
static uint8_t detectLcdAddress() {
  uint8_t candidates[2] = {0x27, 0x3F};
  for (int i = 0; i < 2; i++) {
    Wire.beginTransmission(candidates[i]);
    if (Wire.endTransmission() == 0) {
      Serial.print("Tim thay LCD I2C tai dia chi: 0x");
      Serial.println(candidates[i], HEX);
      return candidates[i];
    }
  }
  Serial.println("Khong do thay LCD, dung mac dinh 0x27");
  return 0x27;
}

void lcdInit() {
  Wire.begin(21, 22);
  uint8_t addr = detectLcdAddress();
  lcd = new LiquidCrystal_I2C(addr, 16, 2);
  lcd->init();
  lcd->backlight();
  lcdShowIdle();
}

void lcdShowIdle() {
  if (!lcd) return;
  lcd->clear();
  lcd->setCursor(0, 0);
  lcd->print("Moi danh gia:");
  lcd->setCursor(0, 1);
  lcd->print("TOT | KHA | TE");
}

void lcdShowThankYou(const char* ratingLabel) {
  if (!lcd) return;
  lcd->clear();
  lcd->setCursor(0, 0);
  lcd->print("Cam on quy khach");
  lcd->setCursor(0, 1);
  lcd->print("Da chon: ");
  lcd->print(ratingLabel);
}

void lcdShowAdmin(const FeedbackData& data) {
  if (!lcd) return;
  char line1[17];
  char line2[17];
  uint32_t total = data.good + data.ok + data.bad;

  snprintf(line1, sizeof(line1), "T:%lu K:%lu X:%lu",
           (unsigned long)data.good,
           (unsigned long)data.ok,
           (unsigned long)data.bad);
  snprintf(line2, sizeof(line2), "Sum:%lu | Giu TE", (unsigned long)total);

  lcd->clear();
  lcd->setCursor(0, 0);
  lcd->print(line1);
  lcd->setCursor(0, 1);
  lcd->print(line2);
}

void lcdShowResetDone() {
  if (!lcd) return;
  lcd->clear();
  lcd->setCursor(0, 0);
  lcd->print("== ADMIN MODE ==");
  lcd->setCursor(0, 1);
  lcd->print("Da xoa du lieu!");
}
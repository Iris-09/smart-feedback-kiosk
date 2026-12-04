#include "config.h"
#include "button_logic.h"
#include "timer_logic.h"
#include "storage.h"
#include "lcd_menu.h"
#include "web_dashboard.h"

enum SystemState {
  STATE_IDLE = 0,
  STATE_COOLDOWN,
  STATE_ADMIN
};

SystemState currentState = STATE_IDLE;
bool showingResetNotice = false;
unsigned long resetNoticeStart = 0;

void printStatsToSerial() {
  FeedbackData d = storageGet();
  Serial.print("[DATA] TOT: ");
  Serial.print(d.good);
  Serial.print(" | KHA: ");
  Serial.print(d.ok);
  Serial.print(" | TE: ");
  Serial.println(d.bad);
}

void setup() {
  Serial.begin(115200);
  buttonsInit();
  timerInit();
  storageInit();
  lcdInit();
  webDashboardInit();
  wdtInit();

  Serial.println("=== SMART FEEDBACK KIOSK READY ===");
  printStatsToSerial();
}

void loop() {
  wdtFeed();
  webDashboardUpdate();

  // === PHAN MOI THEM: Test reboot ('r') va gia lap treo mach ('f') ===
  if (Serial.available()) {
    char cmd = Serial.read();
    if (cmd == 'r' || cmd == 'R') {
      Serial.println("[TEST] Dang khoi dong lai ESP32...");
      ESP.restart();
    } else if (cmd == 'f' || cmd == 'F') {
      Serial.println("[TEST] Gia lap treo firmware! Cho Watchdog tu khoi dong lai sau 5s...");
      while (true) {} // Vong lap vo han khong goi wdtFeed()
    }
  }
  // ===================================================================

  timerUpdate();
  ButtonEvent evt = buttonsUpdate();

  switch (currentState) {
    case STATE_IDLE:
      if (evt == BTN_GOOD_CLICK) {
        storageAddGood();
        lcdShowThankYou("TOT");
        timerStartBuzzer(BUZZER_BEEP_MS);
        timerStartCooldown();
        currentState = STATE_COOLDOWN;
        printStatsToSerial();
      } else if (evt == BTN_OK_CLICK) {
        storageAddOk();
        lcdShowThankYou("KHA");
        timerStartBuzzer(BUZZER_BEEP_MS);
        timerStartCooldown();
        currentState = STATE_COOLDOWN;
        printStatsToSerial();
      } else if (evt == BTN_BAD_CLICK) {
        storageAddBad();
        lcdShowThankYou("TE");
        timerStartBuzzer(BUZZER_BEEP_MS);
        timerStartCooldown();
        currentState = STATE_COOLDOWN;
        printStatsToSerial();
      } else if (evt == BTN_ADMIN_COMBO) {
        timerStartBuzzer(300);
        timerResetAdminTimeout();
        showingResetNotice = false;
        lcdShowAdmin(storageGet());
        currentState = STATE_ADMIN;
        Serial.println("[MODE] Vao che do ADMIN");
      }
      break;

    case STATE_COOLDOWN:
      if (!timerIsCooldownActive()) {
        lcdShowIdle();
        currentState = STATE_IDLE;
        Serial.println("[MODE] Het 3s -> San sang nhan danh gia");
      }
      break;

    case STATE_ADMIN:
      // Sau khi hien thong bao da xoa 1.5s thi cap nhat lai bang thong ke (0-0-0)
      if (showingResetNotice && (millis() - resetNoticeStart >= 1500)) {
        showingResetNotice = false;
        lcdShowAdmin(storageGet());
      }

      if (evt == BTN_RESET_HOLD) {
        storageReset();
        timerStartBuzzer(350);
        timerResetAdminTimeout();
        lcdShowResetDone();
        showingResetNotice = true;
        resetNoticeStart = millis();
        Serial.println("[ADMIN] Da xoa toan bo du lieu ve 0!");
      } else if (evt == BTN_GOOD_CLICK || evt == BTN_OK_CLICK) {
        timerStartBuzzer(100);
        lcdShowIdle();
        currentState = STATE_IDLE;
        Serial.println("[MODE] Thoat ADMIN (thu cong)");
      } else if (timerIsAdminTimeout()) {
        lcdShowIdle();
        currentState = STATE_IDLE;
        Serial.println("[MODE] Thoat ADMIN (tu dong sau 15s)");
      }
      break;
  }
}
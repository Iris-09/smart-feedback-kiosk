#include "timer_logic.h"
#include "config.h"
#include <esp_task_wdt.h>
#include <esp_idf_version.h>

static bool cooldownActive = false;
static unsigned long cooldownStart = 0;

static bool buzzerActive = false;
static unsigned long buzzerStart = 0;
static unsigned long buzzerDuration = 0;

static unsigned long adminLastActivity = 0;

void timerInit() {
  pinMode(PIN_BUZZER, OUTPUT);
  if (USE_ACTIVE_BUZZER) {
    digitalWrite(PIN_BUZZER, LOW);
  } else {
    noTone(PIN_BUZZER);
  }
}

void timerUpdate() {
  unsigned long now = millis();

  // Het 3s -> tu mo khoa spam
  if (cooldownActive && (now - cooldownStart >= COOLDOWN_TIME_MS)) {
    cooldownActive = false;
  }

  // Het thoi gian keu -> tat coi (khong dung delay)
  if (buzzerActive && (now - buzzerStart >= buzzerDuration)) {
    buzzerActive = false;
    if (USE_ACTIVE_BUZZER) {
      digitalWrite(PIN_BUZZER, LOW);
    } else {
      noTone(PIN_BUZZER);
    }
  }
}

void timerStartCooldown() {
  cooldownActive = true;
  cooldownStart = millis();
}

bool timerIsCooldownActive() {
  return cooldownActive;
}

void timerStartBuzzer(unsigned long durationMs) {
  buzzerActive = true;
  buzzerStart = millis();
  buzzerDuration = durationMs;

  if (USE_ACTIVE_BUZZER) {
    digitalWrite(PIN_BUZZER, HIGH);
  } else {
    tone(PIN_BUZZER, 2000);
  }
}

void timerResetAdminTimeout() {
  adminLastActivity = millis();
}

bool timerIsAdminTimeout() {
  return (millis() - adminLastActivity >= ADMIN_TIMEOUT_MS);
}

void wdtInit() {
#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
  esp_task_wdt_config_t wdtConfig;
  wdtConfig.timeout_ms = WDT_TIMEOUT_SEC * 1000;
  wdtConfig.idle_core_mask = 0;
  wdtConfig.trigger_panic = true;
  if (esp_task_wdt_reconfigure(&wdtConfig) != ESP_OK) {
    esp_task_wdt_init(&wdtConfig);
  }
  esp_task_wdt_add(NULL);
#else
  esp_task_wdt_init(WDT_TIMEOUT_SEC, true);
  esp_task_wdt_add(NULL);
#endif
  Serial.println("[WDT] Da bat Hardware Watchdog (5s)");
}

void wdtFeed() {
  esp_task_wdt_reset();
}
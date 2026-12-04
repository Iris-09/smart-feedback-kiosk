#include "timer_logic.h"
#include "config.h"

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
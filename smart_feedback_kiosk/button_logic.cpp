#include "button_logic.h"
#include "config.h"

struct ButtonState {
  uint8_t pin;
  bool lastReading;
  bool stableState;
  unsigned long lastDebounceTime;
};

static ButtonState btns[3] = {
  {PIN_BTN_GOOD, HIGH, HIGH, 0},
  {PIN_BTN_OK,   HIGH, HIGH, 0},
  {PIN_BTN_BAD,  HIGH, HIGH, 0}
};

static bool suppressClick = false;
static unsigned long comboStartTime = 0;
static bool comboFired = false;
static unsigned long badHoldStartTime = 0;
static bool badHoldFired = false;

void buttonsInit() {
  for (int i = 0; i < 3; i++) {
    pinMode(btns[i].pin, INPUT_PULLUP);
  }
}

ButtonEvent buttonsUpdate() {
  unsigned long now = millis();
  ButtonEvent evt = BTN_NONE;
  bool released[3] = {false, false, false};

  // 1. Doc va chong doi (Debounce 50ms) cho 3 nut
  for (int i = 0; i < 3; i++) {
    bool reading = digitalRead(btns[i].pin);
    if (reading != btns[i].lastReading) {
      btns[i].lastDebounceTime = now;
      btns[i].lastReading = reading;
    }
    if ((now - btns[i].lastDebounceTime) >= DEBOUNCE_DELAY_MS) {
      if (reading != btns[i].stableState) {
        bool prev = btns[i].stableState;
        btns[i].stableState = reading;
        // Chi nhan click khi nha nut (LOW -> HIGH) de tranh nham khi bam to hop
        if (prev == LOW && reading == HIGH) {
          released[i] = true;
        }
      }
    }
  }

  bool goodDown = (btns[0].stableState == LOW);
  bool okDown   = (btns[1].stableState == LOW);
  bool badDown  = (btns[2].stableState == LOW);
  int downCount = (goodDown ? 1 : 0) + (okDown ? 1 : 0) + (badDown ? 1 : 0);

  // Bam tu 2 nut cung luc -> khoa su kien click don
  if (downCount >= 2) {
    suppressClick = true;
  }

  // 2. Kiem tra giu dong thoi TOT + TE trong 3s (vao Admin)
  if (goodDown && badDown && !okDown) {
    if (comboStartTime == 0) {
      comboStartTime = now;
    } else if (!comboFired && (now - comboStartTime >= ADMIN_HOLD_TIME_MS)) {
      comboFired = true;
      suppressClick = true;
      evt = BTN_ADMIN_COMBO;
    }
  } else {
    comboStartTime = 0;
  }

  // 3. Kiem tra giu rieng nut TE trong 3s (Reset du lieu)
  if (badDown && !goodDown && !okDown && !comboFired) {
    if (badHoldStartTime == 0) {
      badHoldStartTime = now;
    } else if (!badHoldFired && (now - badHoldStartTime >= ADMIN_HOLD_TIME_MS)) {
      badHoldFired = true;
      suppressClick = true;
      evt = BTN_RESET_HOLD;
    }
  } else {
    badHoldStartTime = 0;
  }

  // 4. Tra ve su kien click don neu hop le
  if (evt == BTN_NONE && !suppressClick) {
    if (released[0]) evt = BTN_GOOD_CLICK;
    else if (released[1]) evt = BTN_OK_CLICK;
    else if (released[2]) evt = BTN_BAD_CLICK;
  }

  // 5. Khi tat ca cac nut da nha het -> mo lai co
  if (downCount == 0) {
    suppressClick = false;
    comboFired = false;
    badHoldFired = false;
  }

  return evt;
}
#ifndef BUTTON_LOGIC_H
#define BUTTON_LOGIC_H

#include <Arduino.h>

enum ButtonEvent {
  BTN_NONE = 0,
  BTN_GOOD_CLICK,
  BTN_OK_CLICK,
  BTN_BAD_CLICK,
  BTN_ADMIN_COMBO,
  BTN_RESET_HOLD
};

void buttonsInit();
ButtonEvent buttonsUpdate();

#endif
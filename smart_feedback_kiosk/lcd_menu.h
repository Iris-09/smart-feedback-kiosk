#ifndef LCD_MENU_H
#define LCD_MENU_H

#include <Arduino.h>
#include "storage.h"

void lcdInit();
void lcdShowIdle();
void lcdShowThankYou(const char* ratingLabel);
void lcdShowAdmin(const FeedbackData& data);
void lcdShowResetDone();

#endif
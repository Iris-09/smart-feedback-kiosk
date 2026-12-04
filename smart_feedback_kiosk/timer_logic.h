#ifndef TIMER_LOGIC_H
#define TIMER_LOGIC_H

#include <Arduino.h>

void timerInit();
void timerUpdate();

void timerStartCooldown();
bool timerIsCooldownActive();

void timerStartBuzzer(unsigned long durationMs);

void timerResetAdminTimeout();
bool timerIsAdminTimeout();

void wdtInit();
void wdtFeed();

#endif
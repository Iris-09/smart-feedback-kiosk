#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// Chan nut nhan (noi GND, dung INPUT_PULLUP)
#define PIN_BTN_GOOD   25
#define PIN_BTN_OK     26
#define PIN_BTN_BAD    27

// Chan coi chip (Buzzer)
#define PIN_BUZZER     14

// Doi thanh true khi nap mach that dung Active Buzzer 5V
// De false khi mo phong tren Wokwi (Wokwi dung coi thu dong)
#define USE_ACTIVE_BUZZER false

// Thoi gian cau hinh (don vi: ms)
#define DEBOUNCE_DELAY_MS   50
#define COOLDOWN_TIME_MS    3000
#define ADMIN_HOLD_TIME_MS  3000
#define ADMIN_TIMEOUT_MS    15000
#define BUZZER_BEEP_MS      150

// Cau hinh Wi-Fi AP noi bo (Web Dashboard)
#define AP_SSID            "Kiosk_Admin"
#define AP_PASSWORD        "12345678"

// Nguong Hardware Watchdog Timer (giay)
#define WDT_TIMEOUT_SEC    5

#endif
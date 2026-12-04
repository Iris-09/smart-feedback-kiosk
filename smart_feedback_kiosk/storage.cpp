#include "storage.h"
#include <Preferences.h>

static Preferences prefs;
static FeedbackData currentData = {0, 0, 0};

void storageInit() {
  // Mo vung nho Flash NVS co ten "kiosk" o che do doc/ghi (false)
  prefs.begin("kiosk", false);
  currentData.good = prefs.getUInt("good", 0);
  currentData.ok   = prefs.getUInt("ok", 0);
  currentData.bad  = prefs.getUInt("bad", 0);
}

FeedbackData storageGet() {
  return currentData;
}

void storageAddGood() {
  currentData.good++;
  prefs.putUInt("good", currentData.good);
}

void storageAddOk() {
  currentData.ok++;
  prefs.putUInt("ok", currentData.ok);
}

void storageAddBad() {
  currentData.bad++;
  prefs.putUInt("bad", currentData.bad);
}

void storageReset() {
  currentData.good = 0;
  currentData.ok   = 0;
  currentData.bad  = 0;
  prefs.putUInt("good", 0);
  prefs.putUInt("ok", 0);
  prefs.putUInt("bad", 0);
}
#ifndef STORAGE_H
#define STORAGE_H

#include <Arduino.h>

struct FeedbackData {
  uint32_t good;
  uint32_t ok;
  uint32_t bad;
};

void storageInit();
FeedbackData storageGet();
void storageAddGood();
void storageAddOk();
void storageAddBad();
void storageReset();

#endif
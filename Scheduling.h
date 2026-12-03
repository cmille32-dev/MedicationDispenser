#ifndef SCHEDULING_H
#define SCHEDULING_H



#include <Arduino.h>

struct CompletionDate{
  int year;
  int month;
  int day;
};


void updateScheduling();
bool getReadyToDispenseStatus(int medNumber, int scheduleNumber);
void storeNewCompletedDate(int medNumber, int scheduleNumber, CompletionDate completedDateData);




















#endif
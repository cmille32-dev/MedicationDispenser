#ifndef SESSION_CONTROLLER_H
#define SESSION_CONTROLLER_H


#include <Arduino.h>
#include "Scheduling.h"

enum class SessionState{
  IDLE,               //waiting for user to click START for dispensing, 
  START,               //index thru isSelected matrix, check if true, if not, skip and check next value, if so, then proceed to dispensiin
  DISPENSING,         //medication is being dispensed, when DispenseState = complete, check if index counter = total numbver of schedules, if so, go to complete, if not, then update countr and go to START
  COMPLETE,           //Dispensing complete, wait for user to press okay, which returns back to IDLE
  ERROR
};

SessionState getSessionState();
void advanceToNextScheduleIndex();
void startSessionController();
void resetSessionController();
void updateSessionController();






#endif

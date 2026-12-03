#ifndef DEVICELOCK_H
#define DEVICELOCK_H

#include <Arduino.h>

enum class LockState{
  LOCKED,                     //default state, locked when no power is applied to lock
  UNLOCKED                    //unlocked state, allow no more than 5sec unlock period as lock is not intended to be unlocked for extended periods of time
};

void initializeLock();
void unlockDeviceLid();
LockState getCurrentLockState();
void updateLockStatus();











#endif
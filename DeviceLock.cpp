#include <Arduino.h>
#include "DeviceLock.h"
#include <Adafruit_MCP23X17.h>

extern Adafruit_MCP23X17 mcp;

static const int DEVICE_LOCK_PIN = 4; //A4 on GPIO expander

static LockState currentLockState = LockState::LOCKED;

static unsigned long currentTime = 0; //timer start variable
static const unsigned long deviceUnlockPeriod = 5000; //5 second unlock period, lock is not intended to be unlocked for extended periods of time. it gets hot

void initializeLock(){

  //set GPIO expander pin for MOSFET driver as output
  mcp.digitalWrite(DEVICE_LOCK_PIN, LOW); //locked by default
  mcp.pinMode(DEVICE_LOCK_PIN, OUTPUT);

}

void unlockDeviceLid(){
  
  currentTime = millis();
  Serial.print("device now unlocked");
  currentLockState = LockState::UNLOCKED;
  mcp.digitalWrite(DEVICE_LOCK_PIN, HIGH); //unlock device


}

LockState getCurrentLockState(){

  return currentLockState;

}

void updateLockStatus(){

  switch (currentLockState){

    case LockState::LOCKED:{
      // default state, after user types in PINcode, event from pincode keyboard will call function to verify pincode and move state to UNLOCKED






    break;
    }
    case LockState::UNLOCKED:{

      if (millis() - currentTime >= deviceUnlockPeriod){

        mcp.digitalWrite(DEVICE_LOCK_PIN, LOW); //lock device
        currentLockState = LockState::LOCKED;
        
      }

      
    break;
    }
  }
}
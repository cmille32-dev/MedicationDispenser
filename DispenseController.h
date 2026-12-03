#ifndef DISPENSE_CONTROLLER_H
#define DISPENSE_CONTROLLER_H

#include <Arduino.h>

enum class DispenseState{
  IDLE,               //waiting for dispensing request, default state
  MEASURING_BASELINE,  //take a baseline measurement
  DISPENSING,         //Motor running, monitoring IR sensor
  VERIFYING_WEIGHT,   //Comparing dispensed weight to baseline weight
  COMPLETE,           //Dispensing verified
  ERROR               //Dispensing failed

};

enum class DispenseError {

  NONE,                //no error
  MOTOR_START_FAILED,  //motor could not be started (invalid motor number provided, or negative number of steps, or a request was made when a motor was already running, only 1 motor is supposed to run at a time)
  PILL_TIMEOUT,        //no pills detected within 15 seconds        
  MAX_STEPS_REACHED,   //motor reached step limit before dispensing enough pills
  WEIGHT_MISMATCH,     //measured weight outside of +/- 10% weight tolerance
  LOAD_CELL_ERROR      // load cell measurement failed
};

DispenseState getDispenseState();   //getter function for retrieiving currentstate
DispenseError getDispenseError();   //getter function for retrieiving current error (needed for UI)




void resetDispenseController();
void acknowledgeDispenseError();
void initializeDispenseController();
void updateDispenseController();
bool startDispensing(int motor, int quantity);
void resetDispenseController();


#endif
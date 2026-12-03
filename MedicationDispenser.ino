#include "Testbench.h"
#include <Adafruit_MCP23X17.h>
#include "Display.h"
#include "DispenseController.h"
#include "RTC_Time.h"
#include "Scheduling.h"
#include "CalibrationController.h"
#include "SessionController.h"
#include "UserInterfaceToSystemConnection.h"
#include "MotorControl.h"
#include "DeviceLock.h"


Adafruit_MCP23X17 mcp; //create GPIO expander object

void setup() {

  initializeDisplay(); //initialize diaplay hardware
  initializeDispenseController(); //also initializes: initializeMotors(); initializeIRSensors(); and initializeLoadCell();
  initializeRTC();
  initializeLock();
}

void loop() {


  // //TEST 1
  // //to block all functions except dispensing during DISPENSING (STEP signal for motors is timing sensitive)

  // updateDispenseController();

  // if (getDispenseState() == DispenseState::DISPENSING){
  //   return;
  // }
  
  // updateScheduling();
  // updateCalibrationController();
  // updateSessionController();
  // updateDisplay();
  // updateUI();


  //TEST 2
  //TODO: USE THIS TO CALCULATE HOW LONG IT TAKES FOR EACH FUNCTION TO excute,  clearly one or some of the functions are taking longer than 2mm to excetute, causing delay to step motor, which leads to motor timeout and error state in DISPENSING

  uint32_t startTime;

  startTime = micros();      //note: micros returns 32bit unsigned long
  updateDispenseController();
  // uint32_t dispenseTime = micros() - startTime;
  // if (dispenseTime > 2000) {
  //   Serial.printf("DispenseController: %lu us\n", (unsigned long)dispenseTime);
  // }

  if (getDispenseState() != DispenseState::DISPENSING){
    disableAllMotors();
  }

  if (getDispenseState() == DispenseState::DISPENSING){ //during dispensing dont run other update functions
    return;
  }

  startTime = micros();
  updateDisplay();
  // uint32_t updateDisplayTime = micros() - startTime;
  // if (updateDisplayTime > 2000) {
  //   Serial.printf("Display: %lu us\n", (unsigned long)updateDisplayTime);
  // }
  
  startTime = micros();
  updateUI();
  // uint32_t updateUITime = micros() - startTime;
  // if (updateUITime > 2000) {
  //   Serial.printf("UI: %lu us\n", (unsigned long)updateUITime);
  // }

  startTime = micros();
  updateScheduling();
  // uint32_t schedulingTime = micros() - startTime;
  // if (schedulingTime > 2000) {
  //   Serial.printf("Scheduling: %lu us\n", (unsigned long)schedulingTime);
  // }

  startTime = micros();
  updateCalibrationController();
  // uint32_t updateCalibrationControllerTime = micros() - startTime;
  // if (updateCalibrationControllerTime > 2000) {
  //   Serial.printf("Calibration Controller: %lu us\n", (unsigned long)updateCalibrationControllerTime);
  // }

  startTime = micros();
  updateSessionController();
  // uint32_t updateSessionControllerTime = micros() - startTime;
  // if (updateSessionControllerTime > 2000) {
  //   Serial.printf("SessionController: %lu us\n", (unsigned long)updateSessionControllerTime);
  // }

  // uint32_t totalLoopTime = dispenseTime + schedulingTime + updateCalibrationControllerTime + updateSessionControllerTime + updateDisplayTime + updateUITime;
  // if (totalLoopTime > 2000) {
  //   Serial.printf("Total Time: %lu us\n", (unsigned long)totalLoopTime);
  // }

  updateLockStatus();
}



  

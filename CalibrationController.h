#ifndef CALIBRATION_CONTROLLER_H
#define CALIBRATION_CONTROLLER_H

enum class CalibrationState {
  IDLE,                   //No calibration operation is active
  READY,                  //The calibration popup is open in UI, waiting for user to click START
  MEASURING_BASELINE,     //measures the empty collection cup
  WAITING_FOR_PILLS,      //waiting for user to add 5 pills to cup
  MEASURING_PILLS,         //measuring the ADC value for the 5 pills placed in the cup by the user
  COMPLETE,               //calibration succeeded and the average ADC increase per pill was stored
  ERROR                   //calibration failed
};


void updateCalibrationController();
bool startCalibration(int medicationNumber);
void continueCalibration(); //to call when user presses READY to start calibartion (go from READY --> MEASURING_BASELINE)           or when user presses continue (to go from WAITING_FOR_PILLS to MEASURING_PILLS),  OR when user presses DONE to return back to IDLE at end of calibnration
void cancelCalibration(); //incase user pushes cancel button (CANCEL BUTTON SHOULD ONLY BE VISIBLE UNTIL BEFORE THE MED DATA GETS UPDATED, ONCE MED DATA GETS UPDATED INSIDE STATE MEASURING_PILLS DO NOT LET USER CANCEL)

CalibrationState getCalibrationState();















#endif
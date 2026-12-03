#include <Arduino.h>

#ifndef USERINTERFACETOSYSTEMCONNECTION_H
#define USERINTERFACETOSYSTEMCONNECTION_H


#ifdef __cplusplus
extern "C"{
#endif


//ui events.c event functions
void handleStartDispensing(); //startDispensingButtonClicked event
void handleUserAcknowledgeError(); //acknowledgeErrorButtonClicked event
void handleEndDispensing(); //returnHomeButtonClicked event
void handleSaveDateTime(); //saveDateAndTime event
void handleSaveScheduleData(); //saveScheduleChanges event
void handleMedicationNameSave(int medNumber); //saveMedication1Name, saveMedication2Name, saveMedication3Name events
void handleAdjustMedicationPillCount(int medNumber); //saveMedication1PillCount, saveMedication2PillCount, saveMedication3PillCount events
void handleMedStartCalibration(int medNumber); //med1StartCalibration, med2StartCalibration, med3StartCalibration events
void handleMedContinueCalibration(); //continueMedication1Calibration, continueMedication2Calibration, continueMedication3Calibration events
void handleEnableSchedules(int medNumber); // medication1Schedule1EnabledChanged, medication1Schedule2EnabledChanged medication1Schedule3EnabledChanged, medication2Schedule1EnabledChanged, medication2Schedule2EnabledChanged medication2Schedule3EnabledChanged, medication3Schedule1EnabledChanged, medication3Schedule2EnabledChanged medication3Schedule3EnabledChanged events
void handleUserPincodeSubmission(); //pincodeSubmitButtonClicked event
void handleDispensingAuthentication(); //setSecurityRequestToDispenseRequest event
void handleUnlockDeviceLid(); //unlockDeviceLidButtonClicked event
void handleSetupOrChangePincode(); //setupOrChangePincodeButtonClicked event
void handleClearMedicationData(int medNumber); //removeMedication1, removeMedication2, removeMedication3 events
void handleCancelCalibration(); //cancelMed1Calibration, cancelMed2Calibration, cancelMed3Calibration events
void handleCancelPinEntry(); //handleCancelPincodeEntry event







#ifdef __cplusplus
}

String getWeekDayLabelString(const bool weekdays[7]); // use for weekday text labels inside of each medication screen

void updateUI();


#endif
#endif

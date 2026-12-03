#include <Arduino.h>
#include "CalibrationController.h"
#include "MedicationManager.h"
#include "Sensors.h"

static CalibrationState currentCalibrationState = CalibrationState::IDLE;

//Medication being calibrated
static int selectedMedication = 0; //0 = none, 1,2 and 3 for medication number


//baseline measurement tracking variables
static long baselineSum = 0;            //sum of ADC readings
static int baselineSamples = 0;         //number of readings collected
static long baselineAverageADC = 0;     // Average baseline ADC reading
static const int requiredSamples = 50;  //number of samples being averaged


//Five pill calibration measurement variables
static long postSum = 0;          //SUM of ADC readings after dispensing
static int postSamples = 0;       //number of samples collected after dispensing
static long postAverageADC = 0;   //average ADC reading after dispensing

//load cell settling period variables
static const unsigned long pillSettlePeriod = 3000; //3 second settling period
static unsigned long settlingStartTime = 0; //timing variable to track the start of the settling period

static const int numOfPillsAveraged = 5; //number of pills to be averaged in calibration process







bool startCalibration(int medicationNumber){

  //reject requests if calibration is already active
  if (currentCalibrationState != CalibrationState::IDLE){
    return false;
  }

  //reject invalid medication number
  if (medicationNumber <1 || medicationNumber > 3){
    return false;
  }

  //pass thru the medication number currently being calibrated
  selectedMedication = medicationNumber;

  //reset baseline measurement variables
  baselineSum = 0;
  baselineSamples = 0;
  baselineAverageADC = 0;

  //reset five pill measurement tracking variables
  postSum = 0;
  postSamples = 0;
  postAverageADC = 0;

  //reset settling timer tracking variable
  settlingStartTime = 0;


  currentCalibrationState = CalibrationState::READY;

  return true;
}

void continueCalibration(){
  if (currentCalibrationState == CalibrationState::READY){
    currentCalibrationState = CalibrationState::MEASURING_BASELINE;
  }
  else if (currentCalibrationState == CalibrationState::WAITING_FOR_PILLS){
    currentCalibrationState = CalibrationState::MEASURING_PILLS;
  }
  else if (currentCalibrationState == CalibrationState::COMPLETE){
    currentCalibrationState = CalibrationState::IDLE;
  }
}

void cancelCalibration(){      //allows user to cancel calibration only up until right before the med data gets updated inside state MEASURING_PILLS
  if (currentCalibrationState == CalibrationState::READY || currentCalibrationState == CalibrationState::MEASURING_BASELINE || currentCalibrationState == CalibrationState::WAITING_FOR_PILLS){
    currentCalibrationState = CalibrationState::IDLE;
  }
}
 
CalibrationState getCalibrationState(){ //getter function to get current claibration state (will need for the UI, so we know what information to be displayed to user during each state (instructions to user))
  return currentCalibrationState;   
}


void updateCalibrationController(){

  switch (currentCalibrationState){

    case CalibrationState::IDLE:{



    break;
    }

    case CalibrationState::READY:{



    break;
    }

    case CalibrationState::MEASURING_BASELINE:{

      int32_t adcReading;

      if (readLoadCellNonBlocking(adcReading) == true){
        baselineSum = baselineSum + adcReading;
        baselineSamples = baselineSamples + 1;
      }

      if (baselineSamples >= requiredSamples){
        baselineAverageADC = baselineSum / baselineSamples;

        Serial.print("baseline Average ADC: ");
        Serial.println(baselineAverageADC);

        currentCalibrationState = CalibrationState::WAITING_FOR_PILLS;

      }




    break;
    }

    case CalibrationState::WAITING_FOR_PILLS:{



    break;
    }

    case CalibrationState::MEASURING_PILLS:{

      int32_t adcReading;
      float averagePillADCIncrease;

      if (millis() - settlingStartTime >= pillSettlePeriod){
        if (readLoadCellNonBlocking(adcReading) == true){
          postSum = postSum + adcReading;
          postSamples = postSamples + 1;

          if(postSamples >= requiredSamples){
            
            postAverageADC = postSum / postSamples;

            //calc avg ADC increase per pill
            averagePillADCIncrease = (postAverageADC - baselineAverageADC)/float(numOfPillsAveraged);

            //retrieve medication data
            MedicationData medication = getMedicationData(selectedMedication);


            if (averagePillADCIncrease > 0.0f){

              //update its calibration information
              medication.isCalibrated = true;
              medication.averagePillADCIncrease = averagePillADCIncrease;
              
              //store new med data
              storeMedicationData(selectedMedication, medication);

              currentCalibrationState = CalibrationState::COMPLETE;

            }
            else{

              currentCalibrationState = CalibrationState::ERROR;
            }

            
            
          }
        }
      }



    break;
    }

    case CalibrationState::COMPLETE:{



    break;
    }

    case CalibrationState::ERROR:{



    break;
    }
  }
}
  
    
    
    
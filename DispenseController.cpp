#include "DispenseController.h"
#include "MotorControl.h"
#include "Sensors.h"
#include "MedicationManager.h"



//Current state of the dispensing process
static DispenseState currentState = DispenseState::IDLE;

//current error during the dispoensing process
static DispenseError currentError = DispenseError::NONE;

//Dispense tracking variables
static int requestedQuantity = 0; //requested number of pills
static int pillsDetected = 0;     //counts number of pills detected
static int activeSensorPin = -1;   //tracks which sensor is active, only 1 needs to be active at a time (the one inside the active dispenser) 8,9,10 for active sensor pins, -1 for no sensor is active
static bool previousBeamBroken = false; //used to avoid repeat detections for same pill
static unsigned long lastPillDetectionTime = 0; // for IR monitoring
static const unsigned long pillDebounceTime = 100; //time to delay new break beam detections (avoid same pill increasing pill counter multiple times)
static int selectedMotor = 0; //Motor selected for the current dispensing operation (0 means none)
static unsigned long lastPillProgressTime = 0; //used for motor timeout
static const unsigned long pillTimeout = 20000; //max 15 sec timeout without detecting a pill (avoids infinite motor rotating)

//load cell measurement tracking variables
static long baselineSum = 0; //sum of ADC readings
static int baselineSamples = 0; //number of readings collected
static long baselineADC = 0; // Average baseline ADC reading
static const int requiredSamples = 50; //number of samples being averaged

//post dispensing load cell measurement variables
static long verificationSum = 0;      //SUM of ADC readings after dispensing
static int verificationSamples = 0;  //number of samples collected after dispensing
static long verificationADC = 0;       //average ADC reading after dispensing
static float activePillADC = 0.0; //average baseline subtracted ADC count increase per pill (used to calculate the expected weight when verifying weight)

static const unsigned long pillSettlePeriod = 3000; //3 second settling period
static unsigned long settlingStartTime = 0; //Time dispensing finished (to start settling period)


void initializeDispenseController(){

  initializeMotors();
  initializeIRSensors();
  initializeLoadCell();

  currentState = DispenseState::IDLE;

  Serial.println("Dispense controller initialized.");
}

bool startDispensing(int motor, int quantity){

  //rejects new request if dispensing is already happening
  if (currentState != DispenseState::IDLE){
    return false;
  }

  //reject invalid motor number and negative pill quantities
  if (motor < 1 || motor > 3 || quantity <= 0){
    return false;
  }

  //retrieve medication data for the current medication being dispensed (motor 1 for med 1, motor 2 for med 2, motor 3 for med 3)
  MedicationData medication = getMedicationData(motor);

  //Reject request if medication has not been calibrated (CALIBRATION IS NECESSARY FOR WEIGHT VERIFICATION, WILL FAIL IF NOT SETUP) //also checks if it is 0.0. it should NEVER be 0.0.
  if (medication.isCalibrated == false || medication.averagePillADCIncrease <= 0.0f){
    return false;
  }

  //reject if pill count is not sufficient
  if (medication.pillCount < quantity){
    return false;
  }

  //clear any existing error from previous dispensing
  currentError = DispenseError::NONE;


  //Store the calibrated ADC increase per pill value
  activePillADC = medication.averagePillADCIncrease;

  requestedQuantity = quantity;
  selectedMotor = motor;
  pillsDetected = 0;
  activeSensorPin = getIRPinForMotor(motor);
  previousBeamBroken = false;
  

  //reset load cell baseline measurement for new medication
  baselineSum = 0;
  baselineSamples = 0;
  baselineADC = 0;

  //reset post dispensing weight verfication varioables 
  verificationSum = 0;
  verificationSamples = 0;
  verificationADC = 0;

  currentState = DispenseState::MEASURING_BASELINE;

  return true;


}

DispenseState getDispenseState(){
  return currentState;
}

DispenseError getDispenseError(){
  return currentError;
}


void resetDispenseController(){
  
  if (currentState == DispenseState::COMPLETE){

    currentState = DispenseState::IDLE;
  }
}

void acknowledgeDispenseError(){
  if (currentState == DispenseState::ERROR){
    currentState = DispenseState::COMPLETE;
  }
}


void updateDispenseController(){

  switch (currentState){

    case DispenseState::IDLE:
    //waiting for dispensing request


    break;

    case DispenseState::MEASURING_BASELINE:{

      int32_t adcReading;

      if (readLoadCellNonBlocking(adcReading) == true){
        baselineSum = baselineSum + adcReading;
        baselineSamples = baselineSamples + 1;
      }
      
      if (baselineSamples >= requiredSamples){
        baselineADC = baselineSum / baselineSamples;

        Serial.print("baseline ADC: ");
        Serial.println(baselineADC);

        if(startMotor(selectedMotor, maxDispenseSteps, true) == false){
          currentError = DispenseError::MOTOR_START_FAILED;
          currentState = DispenseState::ERROR;
          
        }
        else {
          lastPillProgressTime = millis();
          lastPillDetectionTime = millis();
          currentState = DispenseState::DISPENSING;
        }
        
      }




      break;

    }

    case DispenseState::DISPENSING: { //Motor operation and IR monitoring

      //motor opeeration 1 step at a time
      updateMotor();

      //monitoring IR sensor tied to same dispenser as motor between each step
      bool beamBroken = isBeamBroken(activeSensorPin);

      unsigned long currentTime = millis();

      if (beamBroken == true && previousBeamBroken == false) {

        if (currentTime - lastPillDetectionTime >= pillDebounceTime){
          Serial.println("Pill detected");
          pillsDetected = pillsDetected + 1;
          
          lastPillProgressTime = currentTime; //used for motor time out
          lastPillDetectionTime = currentTime; //used for IR filtering
        }
      }

      previousBeamBroken = beamBroken;


      //Requested pill count reached. Proceed to weight verification
      if (pillsDetected >= requestedQuantity) { 
        stopMotor();
        settlingStartTime = millis();
        currentState = DispenseState::VERIFYING_WEIGHT;
      }

      //no pills detected after 15 seconds, stop motor and enter error state
      else if (currentState == DispenseState::DISPENSING && currentTime - lastPillProgressTime >= pillTimeout){ 
        stopMotor();
        currentError = DispenseError::PILL_TIMEOUT;
        currentState = DispenseState::ERROR;
      }
      //all motor steps completed without reaching requested pill quanitity, enter error state
      else if (isMotorRunning() == false){     
        currentError = DispenseError::MAX_STEPS_REACHED;
        currentState = DispenseState::ERROR;
      }

      break;

    }


    case DispenseState::VERIFYING_WEIGHT: {
      //verify the dispensed medication weight

      int32_t adcReading;

      if (millis() - settlingStartTime >= pillSettlePeriod){
        if (readLoadCellNonBlocking(adcReading) == true){
          verificationSum = verificationSum + adcReading;
          verificationSamples = verificationSamples + 1;

          if(verificationSamples >= requiredSamples){

            verificationADC = verificationSum / verificationSamples;

            float expectedADCIncrease = activePillADC * requestedQuantity;
            long actualADCIncrease = verificationADC - baselineADC;

            if (actualADCIncrease >= expectedADCIncrease * 0.92 && actualADCIncrease <= expectedADCIncrease * 1.08){      //allows a +/-10% margin, (Note: verification logic could be reworked later)
          
              
              
              currentState = DispenseState::COMPLETE;
          
            }

            else {
              currentError = DispenseError::WEIGHT_MISMATCH;
              currentState = DispenseState::ERROR;
            }
          }
        }
      }

      break;
    }

    case DispenseState::COMPLETE: {
      //dispensing was successful
      stopMotor();
      //wait for session controller. if more meds needed, loops thru dispense controller again, if not, ends dispensing


      break;

    }


    case DispenseState::ERROR: {
      //Handle dispensing/verification errors


      break;

    }

  }
}





